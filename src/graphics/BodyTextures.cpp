#include "graphics/BodyTextures.hpp"

#include <csetjmp>
#include <cstdio>
#include <memory>
#include <optional>
#include <utility>
#include <vector>
#include <glad/gl.h>
#include <jpeglib.h>

namespace {

struct JpegError
{
    jpeg_error_mgr manager;
    std::jmp_buf recovery;
    char message[JMSG_LENGTH_MAX];
};

struct JpegDecoder
{
    jpeg_decompress_struct info{};
    JpegError error{};
    std::vector<JSAMPLE> pixels;

    ~JpegDecoder() { jpeg_destroy_decompress(&info); }
};

struct JpegImage
{
    GLsizei width;
    GLsizei height;
    std::vector<JSAMPLE> pixels;
};

std::optional<JpegImage> decodeJpeg(const char* path)
{
    const auto closeFile = [](std::FILE* file) { std::fclose(file); };
    const std::unique_ptr<std::FILE, decltype(closeFile)> file(
        std::fopen(path, "rb"), closeFile);
    if (!file)
    {
        std::fprintf(stderr, "Cannot open texture: %s\n", path);
        return std::nullopt;
    }

    // Keep decoder state on the heap so libjpeg can jump back on a decode error.
    const auto decoder = std::make_unique<JpegDecoder>();
    auto& info = decoder->info;
    info.err = jpeg_std_error(&decoder->error.manager);
    info.err->error_exit = [](j_common_ptr info) {
        auto& error = *reinterpret_cast<JpegError*>(info->err);
        info->err->format_message(info, error.message);
        std::longjmp(error.recovery, 1);
    };
    if (setjmp(decoder->error.recovery))
    {
        std::fprintf(stderr, "Cannot decode texture %s: %s\n", path, decoder->error.message);
        return std::nullopt;
    }

    jpeg_create_decompress(&info);
    jpeg_stdio_src(&info, file.get());
    jpeg_read_header(&info, TRUE);
    info.out_color_space = JCS_RGB;
    jpeg_start_decompress(&info);
    const auto width = static_cast<GLsizei>(info.output_width);
    const auto height = static_cast<GLsizei>(info.output_height);
    const auto rowSize = static_cast<std::size_t>(width) * 3;
    decoder->pixels.resize(rowSize * height);
    while (info.output_scanline < info.output_height)
    {
        auto* row = decoder->pixels.data() + rowSize * info.output_scanline;
        jpeg_read_scanlines(&info, &row, 1);
    }
    jpeg_finish_decompress(&info);
    return JpegImage{width, height, std::move(decoder->pixels)};
}

GLuint loadJpegTexture(const char* path)
{
    const auto image = decodeJpeg(path);
    if (!image)
        return 0;

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    GLint unpackAlignment;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &unpackAlignment);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, image->width, image->height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, image->pixels.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, unpackAlignment);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

}

BodyTextures::~BodyTextures()
{
    destroy();
}

void BodyTextures::init()
{
    destroy();

    textures[static_cast<std::size_t>(Id::Star)] = loadJpegTexture("assets/textures/star.jpg");
    textures[static_cast<std::size_t>(Id::Mars)] = loadJpegTexture("assets/textures/mars.jpg");
    textures[static_cast<std::size_t>(Id::Jupiter)] = loadJpegTexture("assets/textures/jupiter.jpg");
}

bool BodyTextures::bind(Id id) const
{
    const auto texture = textures[static_cast<std::size_t>(id)];
    glBindTexture(GL_TEXTURE_2D, texture);
    return texture != 0;
}

void BodyTextures::destroy()
{
    for (auto& texture : textures)
    {
        if (texture != 0)
        {
            glDeleteTextures(1, &texture);
            texture = 0;
        }
    }
}
