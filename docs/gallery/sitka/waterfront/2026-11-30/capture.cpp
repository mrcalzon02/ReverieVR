// Reproducible stereo captures from the same Sitka translation unit as the Android module.
#define REVERIE_SITKA_INTEGRATION_RANGE 1
#include "sitka_terrain_module.cpp"
#include <EGL/egl.h>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
namespace {
std::filesystem::path asset_root;
std::string saved;

int32_t copyBytes(const std::string& content, void* out, uint32_t capacity, uint32_t* size) {
    *size = static_cast<uint32_t>(content.size());
    if (!out || capacity < content.size())
        return REVERIE_NATIVE_SAVE_BUFFER_TOO_SMALL;
    std::memcpy(out, content.data(), content.size());
    return REVERIE_NATIVE_SAVE_OK;
}
int32_t readAsset(const char* name, void* out, uint32_t capacity, uint32_t* size) {
    *size = 0;
    const std::string key{name};
    std::filesystem::path path;
    if (key == reverie::native::horizon::kPaths[0])
        path = std::filesystem::path("app/src/main/assets") / key;
    else if (key.rfind("sitka/coast/", 0) == 0 && key.find("..") == std::string::npos)
        path = asset_root / key;
    else
        return REVERIE_NATIVE_SAVE_NOT_FOUND;
    std::ifstream input(path, std::ios::binary);
    if (!input)
        return REVERIE_NATIVE_SAVE_NOT_FOUND;
    const std::string bytes{std::istreambuf_iterator<char>(input), {}};
    return copyBytes(bytes, out, capacity, size);
}
int32_t readSave(const char*, void* out, uint32_t capacity, uint32_t* size) {
    *size = 0;
    if (saved.empty())
        return REVERIE_NATIVE_SAVE_NOT_FOUND;
    if (!out) {
        *size = static_cast<uint32_t>(saved.size());
        return REVERIE_NATIVE_SAVE_OK;
    }
    return copyBytes(saved, out, capacity, size);
}
int32_t writeSave(const char*, const void* data, uint32_t size) {
    saved.assign(static_cast<const char*>(data), size);
    return REVERIE_NATIVE_SAVE_OK;
}
void logLine(int32_t, const char*, const char* message) { std::cout << message << "\n"; }

using Vec = std::array<float, 3>;
Vec cross(Vec a, Vec b) {
    return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}
float dot(Vec a, Vec b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
Vec norm(Vec v) {
    const float l = std::sqrt(dot(v, v));
    return {v[0] / l, v[1] / l, v[2] / l};
}
constexpr int eyeWidth = 736, eyeHeight = 480;
std::filesystem::path output_path;
template <typename Render>
void capture(const std::string& name, Vec position, Vec direction, float field, Render render,
             bool studio = false) {
    // Mono player coordinates with distinct left/right eye offsets; camera transforms match the
    // shell's column-major ABI.
    const auto forward = norm(direction), right = norm(cross(forward, {0, 1, 0})),
               up = cross(right, forward);
    glEnable(GL_SCISSOR_TEST);
    for (int i = 0; i < 2; ++i) {
        glViewport(i * eyeWidth, 0, eyeWidth, eyeHeight);
        glScissor(i * eyeWidth, 0, eyeWidth, eyeHeight);
        glDepthMask(GL_TRUE);
        if (studio)
            glClearColor(.08f, .12f, .16f, 1.f);
        else
            glClearColor(.015f, .02f, .025f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ReverieNativeEyeV1 eye{};
        eye.struct_size = sizeof eye;
        eye.eye_index = i;
        const float view[] = {right[0],
                              up[0],
                              -forward[0],
                              0,
                              right[1],
                              up[1],
                              -forward[1],
                              0,
                              right[2],
                              up[2],
                              -forward[2],
                              0,
                              -dot(position, right) + (i ? -.032f : .032f),
                              -dot(position, up),
                              dot(position, forward),
                              1};
        std::copy(view, view + 16, eye.view);
        const float f = 1.f / std::tan(field * 3.14159265f / 360.f);
        eye.projection[0] = f * float(eyeHeight) / float(eyeWidth);
        eye.projection[5] = f;
        eye.projection[10] = -(30.f + .10f) / (30.f - .10f);
        eye.projection[11] = -1;
        eye.projection[14] = -2.f * 30.f * .10f / (30.f - .10f);
        assert(render(&eye));
    }
    glDisable(GL_SCISSOR_TEST);
    glFinish();
    assert(glGetError() == GL_NO_ERROR);
    std::vector<unsigned char> pixels(eyeWidth * eyeHeight * 2 * 4);
    glReadPixels(0, 0, eyeWidth * 2, eyeHeight, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    assert(glGetError() == GL_NO_ERROR);
    std::ofstream out(output_path / (name + ".ppm"), std::ios::binary);
    out << "P6\n" << 2 * eyeWidth << " " << eyeHeight << "\n255\n";
    for (int y = eyeHeight - 1; y >= 0; --y)
        for (int x = 0; x < 2 * eyeWidth; ++x)
            out.write(reinterpret_cast<const char*>(&pixels[(y * 2 * eyeWidth + x) * 4]), 3);
    assert(out.good());
    std::cout << name << " captured stereo " << eyeWidth << "x" << eyeHeight << " per eye\n";
}
}  // namespace
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "usage: sitka-capture STAGED_ASSET_DIR OUTPUT_DIR\n";
        return 2;
    }
    asset_root = argv[1];
    output_path = argv[2];
    std::filesystem::create_directories(output_path);
    const auto display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    EGLint major = 0, minor = 0;
    assert(eglInitialize(display, &major, &minor) && eglBindAPI(EGL_OPENGL_ES_API));
    const EGLint cfg[] = {EGL_SURFACE_TYPE,
                          EGL_PBUFFER_BIT,
                          EGL_RENDERABLE_TYPE,
                          EGL_OPENGL_ES2_BIT,
                          EGL_RED_SIZE,
                          8,
                          EGL_GREEN_SIZE,
                          8,
                          EGL_BLUE_SIZE,
                          8,
                          EGL_DEPTH_SIZE,
                          16,
                          EGL_NONE};
    EGLConfig config{};
    EGLint count;
    assert(eglChooseConfig(display, cfg, &config, 1, &count) && count == 1);
    const EGLint surf[] = {EGL_WIDTH, 2 * eyeWidth, EGL_HEIGHT, eyeHeight, EGL_NONE},
                 attr[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    const auto surface = eglCreatePbufferSurface(display, config, surf);
    const auto context = eglCreateContext(display, config, EGL_NO_CONTEXT, attr);
    assert(eglMakeCurrent(display, surface, surface, context));
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << " " << glGetString(GL_VERSION) << "\n";
    ReverieNativeHostV1 host{};
    host.struct_size = sizeof(host);
    host.abi_version = REVERIE_NATIVE_MODULE_ABI_VERSION;
    host.read_asset = readAsset;
    host.read_save = readSave;
    host.write_save = writeSave;
    host.log = logLine;
    const auto* module = reverie_native_module_entry_v1();
    State* game = static_cast<State*>(module->create(&host));
    assert(game && game->geo_tiles && module->on_gl_context_created(game));
    assert(game->horizon_gpu.ready(0u) && game->crescent_buildings);
    ReverieNativeInputV1 input{};
    input.struct_size = sizeof(input);
    input.pointer_kind = REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
    input.pointer_direction[2] = -1.f;
    input.listener_valid = 1;
    input.listener_right[0] = 1.f;
    input.delta_seconds = .05f;
    auto tick = [&](float x = 0, float y = 0, bool secondary = false, bool primary = false) {
        input.move_x = x;
        input.move_y = y;
        input.secondary_down = secondary;
        input.primary_down = primary;
        module->update(game, &input);
    };
    auto snap = [&](const std::string& name, Vec head, float fov = 76.f) {
        for (int k = 0; k < 8; ++k)
            tick();
        assert(module->prepare_frame(game));
        capture(name, {0, 0, 0}, head, fov,
                [&](auto* eye) { return module->render_eye(game, eye); });
    };
    // Walk to each viewpoint through the ordinary controller input. Read the resulting pose to stop
    // at the mark.
    auto ground = [&](float x, float z) {
        for (int i = 0; i < 500; ++i) {
            const auto pos = game->walk_session->pose();
            const float dx = x - pos.x, dz = z - pos.z, d = std::hypot(dx, dz);
            if (d < .09f)
                break;
            tick(dx / d, dz / d);
        }
        const auto pos = game->walk_session->pose();
        std::cout << "walked to " << pos.x << ", " << pos.z << "\n";
        assert(std::hypot(x - pos.x, z - pos.z) < .13f);
        tick();
    };
    auto crescent = [&](float distance) {
        for (int i = 0; i < 1500; ++i) {
            float delta = distance - game->fishing.fishing.journal.crescent_cm * .01f;
            if (std::abs(delta) < .08f)
                break;
            tick(0, std::clamp(-delta / .2f, -1.f, 1.f));
        }
        assert(std::abs(distance - game->fishing.fishing.journal.crescent_cm * .01f) < .08f);
        tick();
    };
    tick();
    ground(1.1f, 7.5f);
    snap("practice-office", {-12.4f, .7f, -12.f}, 56.f);
    ground(1.55f, -1.8f);
    snap("practice-berth", {4.5f, -1.15f, 1.8f}, 55.f);
    tick(-1, 0, true);
    tick();
    assert(OnCrescent(*game));
    tick(1, 0);
    tick();
    assert(game->crescent_deck_view);
    snap("crescent-waterfront", {.04f, .09f, 1.f}, 69.f);
    tick(-1, 0);
    tick();
    assert(!game->crescent_deck_view);
    tick(0, 0, false, true);
    tick();
    assert(game->fishing.fishing.journal.crescent_job == 1);
    const auto& stops = reverie::sitka::CrescentDistances();
    crescent(stops[4]);
    snap("crescent-overview", {0, 0, -1});
    tick(1, 0);
    tick();
    assert(game->crescent_deck_view);

    crescent(stops[4] - 27.5f);
    snap("crescent-trawler", {-1.f, -.13f, -.68f}, 76.f);
    tick(-1, 0, true);
    tick();
    assert(!OnCrescent(*game));
    tick(1, 0, true);
    tick();
    assert(game->geo_view);
    const auto& station = reverie::sitka::kSurveyRoute[0];
    for (int i = 0; i < 650; ++i) {
        const double dx = station.east - game->geo_east, dn = station.north - game->geo_north;
        if (std::hypot(dx, dn) < 4.)
            break;
        tick(float(std::clamp(dx / 4., -1., 1.)), float(std::clamp(-dn / 4., -1., 1.)));
    }
    assert(std::hypot(station.east - game->geo_east, station.north - game->geo_north) < 4.);
    snap("survey", {0.f, 0.f, -1.f});
    module->release_gl_context(game);
    module->destroy(game);
    // The four exterior plates exercise the actual purchased hull/fitout generator outside the
    // gameplay camera.
    using namespace reverie::sitka;
    for (unsigned hull = 0; hull < 4; ++hull) {
        HelmProgress fittings;
        fittings.hull = hull;
        if (hull > 0)
            fittings.owned = HelmMask(HelmItem::Battery) | HelmMask(HelmItem::Outboard) |
                             HelmMask(HelmItem::RodRacks);
        if (hull > 1)
            fittings.owned |= HelmMask(HelmItem::Roof) | HelmMask(HelmItem::Outriggers);
        if (hull == 3)
            fittings.owned = 65535;
        TerrainGl gl;
        auto mesh = BuildBoatMesh(fittings);
        assert(gl.Create(mesh, Lighting{}));
        const float length = kDecks[hull].bow - kDecks[hull].stern,
                    center = (kDecks[hull].bow + kDecks[hull].stern) / 2;
        const Vec target = {0, hull > 1 ? .15f : -.27f, center}, offset = {-.99f, .48f, .78f};
        Vec dir = {-offset[0], -offset[1], -offset[2]},
            cam = {target[0] + offset[0] * length, target[1] + offset[1] * length,
                   target[2] + offset[2] * length};
        capture(
            "hull-" + std::to_string(hull), cam, dir, 37.f,
            [&](auto* eye) { return gl.RenderEye(eye); }, true);
        gl.Release();
    }
    assert(eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT));
    assert(eglDestroyContext(display, context) && eglDestroySurface(display, surface) &&
           eglTerminate(display));
}
