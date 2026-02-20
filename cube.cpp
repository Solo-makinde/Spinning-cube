#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <vector>
#include <string>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
static void sleep_ms(int ms) { Sleep(ms); }
#else
#include <unistd.h>
static void sleep_ms(int ms) { usleep(ms * 1000); }
#endif

static const int kWidth = 80;
static const int kHeight = 40;

struct Vec3 {
    float x, y, z;
};

static Vec3 rotateX(const Vec3& v, float a) {
    float s = std::sin(a), c = std::cos(a);
    return {v.x, v.y * c - v.z * s, v.y * s + v.z * c};
}

static Vec3 rotateY(const Vec3& v, float a) {
    float s = std::sin(a), c = std::cos(a);
    return {v.x * c + v.z * s, v.y, -v.x * s + v.z * c};
}

static Vec3 rotateZ(const Vec3& v, float a) {
    float s = std::sin(a), c = std::cos(a);
    return {v.x * c - v.y * s, v.x * s + v.y * c, v.z};
}

int main() {
    std::vector<char> buffer(kWidth * kHeight);
    std::vector<float> zbuffer(kWidth * kHeight);

    float A = 0.0f, B = 0.0f, C = 0.0f;
    const float cubeSize = 1.0f;
    const float distance = 3.0f;
    const float fov = 60.0f; // degrees
    const float fovScale = (kWidth / 2.0f) / std::tan(fov * 0.5f * (3.1415926f / 180.0f));

    auto clearScreen = []() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    };

    while (true) {
        std::fill(buffer.begin(), buffer.end(), ' ');
        std::fill(zbuffer.begin(), zbuffer.end(), 0.0f);

        // Sample points on cube faces
        for (int face = 0; face < 6; ++face) {
            for (int i = -20; i <= 20; ++i) {
                for (int j = -20; j <= 20; ++j) {
                    float u = i / 20.0f;
                    float v = j / 20.0f;
                    Vec3 p;

                    // 6 faces of the cube
                    switch (face) {
                        case 0: p = { cubeSize, u * cubeSize, v * cubeSize }; break; // +X
                        case 1: p = { -cubeSize, u * cubeSize, v * cubeSize }; break; // -X
                        case 2: p = { u * cubeSize, cubeSize, v * cubeSize }; break; // +Y
                        case 3: p = { u * cubeSize, -cubeSize, v * cubeSize }; break; // -Y
                        case 4: p = { u * cubeSize, v * cubeSize, cubeSize }; break; // +Z
                        case 5: p = { u * cubeSize, v * cubeSize, -cubeSize }; break; // -Z
                    }

                    // Rotate
                    Vec3 r = rotateX(rotateY(rotateZ(p, C), B), A);

                    // Perspective projection
                    float z = r.z + distance;
                    if (z <= 0.1f) continue;

                    int x = (int)(kWidth / 2 + r.x * fovScale / z);
                    int y = (int)(kHeight / 2 - r.y * fovScale / z);

                    if (x < 0 || x >= kWidth || y < 0 || y >= kHeight) continue;

                    int idx = x + y * kWidth;
                    float invz = 1.0f / z;

                    if (invz > zbuffer[idx]) {
                        zbuffer[idx] = invz;
                        // Pick a digit based on depth/face
                        char digit = char('0' + (face % 10));
                        buffer[idx] = digit;
                    }
                }
            }
        }

        clearScreen();
        for (int y = 0; y < kHeight; ++y) {
            std::cout.write(&buffer[y * kWidth], kWidth);
            std::cout << "\n";
        }

        A += 0.03f;
        B += 0.02f;
        C += 0.01f;

        sleep_ms(30);
    }

    return 0;
}
