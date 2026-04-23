#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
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
    Point2D v1;
    Point2D v2;
    Point2D v3;
};

struct BoundingBox {
    int xmin;
    int xmax;
    int ymin;
    int ymax;
};

using namespace std;

BoundingBox computeBoundingBox(const Triangle &tri) {
    BoundingBox box;
    box.xmin = min({tri.v1.x, tri.v2.x, tri.v3.x});
    box.xmax = max({tri.v1.x, tri.v2.x, tri.v3.x});
    box.ymin = min({tri.v1.y, tri.v2.y, tri.v3.y});
    box.ymax = max({tri.v1.y, tri.v2.y, tri.v3.y});
    return box;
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
	string filename(argv[1]);
	int width = atoi(argv[2]);
	int height = atoi(argv[3]);
	
	Triangle tri;
	tri.v1.x = atoi(argv[4]);
	tri.v1.y = atoi(argv[5]);
	tri.v2.x = atoi(argv[6]);
	tri.v2.y = atoi(argv[7]);
	tri.v3.x = atoi(argv[8]);
	tri.v3.y = atoi(argv[9]);
	
	auto image = make_shared<Image>(width, height);
	
	BoundingBox box = computeBoundingBox(tri);
	
	Color cyan{0, 200, 255};
	for(int y = box.ymin; y <= box.ymax; ++y) {
		for(int x = box.xmin; x <= box.xmax; ++x) {
			image->setPixel(x, y, cyan.r, cyan.g, cyan.b);
		}
	}
	
	Color red{255, 0, 0};
	image->setPixel(tri.v1.x, tri.v1.y, red.r, red.g, red.b);
	image->setPixel(tri.v2.x, tri.v2.y, red.r, red.g, red.b);
	image->setPixel(tri.v3.x, tri.v3.y, red.r, red.g, red.b);
	
	image->writeToFile(filename);
	return 0;
}
