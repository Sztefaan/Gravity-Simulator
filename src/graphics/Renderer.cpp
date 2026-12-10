#include "graphics/Renderer.hpp"
#include "graphics/MeshGenerator.hpp"

#include <algorithm>
#include <array>
#include <vector>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <csetjmp>
#include <cstdio>
#include <memory>
#include <numbers>
#include <random>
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

GLuint loadJpegTexture(const char* path)
{
    const auto closeFile = [](std::FILE* file) { std::fclose(file); };
    const std::unique_ptr<std::FILE, decltype(closeFile)> file(
        std::fopen(path, "rb"), closeFile);
    if (!file)
    {
        std::fprintf(stderr, "Cannot open texture: %s\n", path);
        return 0;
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
        return 0;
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
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, decoder->pixels.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, unpackAlignment);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

}

Renderer::Renderer(unsigned width, unsigned height) : camera(width, height) {}

void Renderer::init(unsigned width, unsigned height)
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glClearColor(0.006f, 0.009f, 0.02f, 1.0f);

    shader.load(
        "assets/shaders/sphere.vert",
        "assets/shaders/sphere.frag"
    );
    // might be implemented if faced performance issues 
    // spheres[0] = MeshGenerator::generateSphere(1, 12, 6);
    // spheres[1] = MeshGenerator::generateSphere(1, 24, 12);
    // spheres[2] = MeshGenerator::generateSphere(1, 36, 18);
    // spheres[3] = MeshGenerator::generateSphere(1, 64, 32);
    // spheres[4] = MeshGenerator::generateSphere(1, 128, 64);

    sphere = MeshGenerator::generateSphere(1.f, 36, 18);

    starShader.load("assets/shaders/stars.vert", "assets/shaders/stars.frag");

    std::mt19937 rng{42};
    std::uniform_real_distribution<float> random(0.0f, 1.0f);
    constexpr int starCount = 4500;
    constexpr glm::vec2 corners[] = {
        {-1.0f, -1.0f}, {1.0f, -1.0f}, {1.0f, 1.0f},
        {-1.0f, -1.0f}, {1.0f, 1.0f}, {-1.0f, 1.0f},
    };
    std::vector<Vertex> vertices;
    vertices.reserve(starCount * 6);

    for (int i = 0; i < starCount; ++i)
    {
        const float z = 2.0f * random(rng) - 1.0f;
        const float angle = 2.0f * std::numbers::pi_v<float> * random(rng);
        const float xy = std::sqrt(1.0f - z * z);
        const float brightness = random(rng);

        Vertex star{};
        star.position[0] = 50.0f * xy * std::cos(angle);
        star.position[1] = 50.0f * xy * std::sin(angle);
        star.position[2] = 50.0f * z;
        star.u = 3.0f + 3.0f * brightness * brightness;
        star.v = 0.4f + 0.6f * brightness;
        for (const glm::vec2& corner : corners)
        {
            // The star mesh uses the normal attribute for quad corner coordinates.
            star.normal[0] = corner.x;
            star.normal[1] = corner.y;
            vertices.push_back(star);
        }
    }

    stars.init(vertices);

    glGenVertexArrays(1, &trailVao);
    glGenBuffers(1, &trailVbo);
    glBindVertexArray(trailVao);
    glBindBuffer(GL_ARRAY_BUFFER, trailVbo);
    glBufferData(GL_ARRAY_BUFFER, (RenderBody::maxTrailSamples + 1) * sizeof(glm::vec3),
                 nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // textures loaded to bodyTextures array 
    bodyTextures[static_cast<std::size_t>(RenderBody::Texture::Star)] =
        loadJpegTexture("assets/textures/star.jpg");
    bodyTextures[static_cast<std::size_t>(RenderBody::Texture::Mars)] =
        loadJpegTexture("assets/textures/mars.jpg");
    bodyTextures[static_cast<std::size_t>(RenderBody::Texture::Jupiter)] =
        loadJpegTexture("assets/textures/jupiter.jpg");
    resize(width, height);
}

void Renderer::resize(unsigned width, unsigned height)
{
    framebufferSize = glm::vec2(width, height);
    glViewport(
        0,
        0,
        width,
        height
    );

    camera.resize(width, height);
}

void Renderer::render(const std::vector<RenderBody>& bodies)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const glm::mat4 skyView(glm::mat3(camera.getViewMatrix()));

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    starShader.use();
    starShader.setMat4("uView", skyView);
    starShader.setMat4("uProjection", camera.getProjectionMatrix());
    starShader.setVec2("uFramebufferSize", framebufferSize);
    stars.draw();

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    shader.use();
    shader.setMat4("uView", camera.getViewMatrix());
    shader.setMat4("uProjection", camera.getProjectionMatrix());
    shader.setInt("uUseTexture", 0);

    std::array<glm::vec3, RenderBody::maxTrailSamples + 1> trailVertices;
    shader.setMat4("uModel", glm::mat4(1.0f));
    glBindVertexArray(trailVao);
    glBindBuffer(GL_ARRAY_BUFFER, trailVbo);
    for (const auto& body : bodies)
    {
        if (body.trail.empty())
            continue;

        const auto sampleCount = std::min(body.trail.size(), RenderBody::maxTrailSamples);
        std::copy_n(body.trail.end() - sampleCount, sampleCount, trailVertices.begin());
        trailVertices[sampleCount] = body.position;
        const auto vertexCount = sampleCount + 1;

        glBufferSubData(GL_ARRAY_BUFFER, 0, vertexCount * sizeof(glm::vec3), trailVertices.data());
        shader.setVec3("uColor", body.color * 0.45f);
        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(vertexCount));
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    shader.setInt("uTexture", 0);
    glActiveTexture(GL_TEXTURE0);

    for (const auto& b : bodies)
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), b.position);
        model = glm::scale(model, glm::vec3(b.radius));

        shader.setMat4("uModel", model);
        shader.setVec3("uColor", b.color);
        const auto texture = bodyTextures[static_cast<std::size_t>(b.texture)];
        shader.setInt("uUseTexture", texture != 0);
        glBindTexture(GL_TEXTURE_2D, texture);
        // spheres[b.detail].draw();
        sphere.draw();
    }
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Renderer::shutdown()
{
    glDeleteTextures(static_cast<GLsizei>(bodyTextures.size()), bodyTextures.data());
    bodyTextures.fill(0);
    glDeleteBuffers(1, &trailVbo);
    glDeleteVertexArrays(1, &trailVao);
    trailVbo = 0;
    trailVao = 0;
    // for(auto& x : spheres){
    //     x.destroy();
    // }
    stars.destroy();
    starShader.destroy();
    sphere.destroy();
    shader.destroy();
}
Camera& Renderer::getCamera() noexcept{
    return camera;
}
