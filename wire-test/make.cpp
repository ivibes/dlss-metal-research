// Writes the 144 input frames of one scene: make SCENE WIDTH HEIGHT OUTPUT_FOLDER
// i.rgba16f is linear color, i.rg16f backward motion in input pixels, i.r32f reversed depth. frames.csv has the jitter.
#include "wires.hpp"
#include <filesystem>
#include <vector>
int main(int argc, char** argv) {
    if (argc != 5) { fprintf(stderr, "usage: make SCENE WIDTH HEIGHT OUTPUT_FOLDER\n"); return 2; }
    const int w = atoi(argv[2]), h = atoi(argv[3]);
    const wires::Setup scene(w, h, argv[1], "aligned");
    const std::filesystem::path out(argv[4]);
    if (!std::filesystem::create_directory(out)) { fprintf(stderr, "the output folder must be new\n"); return 1; }
    std::vector<uint16_t> color(size_t(w) * h * 4), motion(size_t(w) * h * 2);
    std::vector<float> depth(size_t(w) * h);
    FILE* csv = fopen((out / "frames.csv").c_str(), "w");
    fprintf(csv, "frame,input_width,input_height,output_width,output_height,jitter_x,jitter_y,reset\n");
    for (int i = 0; i < wires::frames; ++i) {
        scene.fill(i, color.data(), motion.data(), depth.data());
        auto save = [&](const char* kind, const void* data, size_t bytes) {
            FILE* f = fopen((out / (std::to_string(i) + kind)).c_str(), "wb");
            const bool ok = f && fwrite(data, 1, bytes, f) == bytes;
            if (!f || fclose(f) || !ok) { fprintf(stderr, "write failed\n"); exit(1); }
        };
        save(".rgba16f", color.data(), color.size() * 2);
        save(".rg16f", motion.data(), motion.size() * 2);
        save(".r32f", depth.data(), depth.size() * 4);
        const auto j = scene.metadata(i);
        fprintf(csv, "%d,%d,%d,%d,%d,%.9g,%.9g,%d\n", i, w, h, wires::W, wires::H, j.x, j.y, i == 0);
    }
    return fclose(csv) ? 1 : 0;
}
