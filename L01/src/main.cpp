#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <array>
#include "Image.h"

struct Color {
	unsigned char r;
	unsigned char g;
	unsigned char b;
};

struct Point2D {
    int x;
    int y;
};

struct Triangle {
    std::array<Point2D, 3> vertices;
};

struct BoundingBox {
    int xmin;
    int xmax;
    int ymin;
    int ymax;
};

using namespace std;

BoundingBox computeBoundingBox(const Triangle& tri) {
    const auto& [v1, v2, v3] = tri.vertices;
    return {min({v1.x, v2.x, v3.x}), max({v1.x, v2.x, v3.x}),
            min({v1.y, v2.y, v3.y}), max({v1.y, v2.y, v3.y})};
}

inline Triangle makeTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    return {{Point2D{x1, y1}, Point2D{x2, y2}, Point2D{x3, y3}}};
}

void usage(const char* programName) {
    cout << "Usage: " << programName << "  <width> <height> <v1x> <v1y> <v2x> <v2y> <v3x> <v3y>" << endl;
}

int main(int argc, char **argv)
{
	if(argc < 9) {
		usage(argv[0]);
		exit(1);
	}
	const string filename(argv[1]);
	const int width = atoi(argv[2]);
	const int height = atoi(argv[3]);
	
	const Triangle tri = makeTriangle(
	    atoi(argv[4]), atoi(argv[5]),
	    atoi(argv[6]), atoi(argv[7]),
	    atoi(argv[8]), atoi(argv[9])
	);
	
	auto image = make_shared<Image>(width, height);
	
	const BoundingBox box = computeBoundingBox(tri);
	
	constexpr Color cyan{0, 200, 255};
	for(int y = box.ymin; y <= box.ymax; ++y) {
	    for(int x = box.xmin; x <= box.xmax; ++x) {
	        image->setPixel(x, y, cyan.r, cyan.g, cyan.b);
	    }
	}
	
	constexpr Color red{255, 0, 0};
	for(const auto& vertex : tri.vertices) {
	    image->setPixel(vertex.x, vertex.y, red.r, red.g, red.b);
	}
	
	image->writeToFile(filename);
	return 0;
}