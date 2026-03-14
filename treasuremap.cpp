/**
 * @file treasuremap.cpp
 * @description Implementations for PA2, TreasureMap class
 * @author (your CWLs)
**/

#include "treasuremap.h"
#include "queue.h"
using namespace std;

TreasureMap::TreasureMap(const PNG& baseim, const PNG& mazeim, pair<int, int> s) {
	base = baseim;
    maze = mazeim;
    start = s;
}

void TreasureMap::SetGrey(PNG& im, pair<int, int> loc) {
	RGBAPixel* pixel = im.getPixel(loc.first, loc.second);
    pixel->r = 2 * (pixel->r / 4);
    pixel->g = 2 * (pixel->g / 4);
    pixel->b = 2 * (pixel->b / 4);
}

void TreasureMap::SetLOB(PNG& im, pair<int, int> loc, int d) {
	RGBAPixel* pixel = im.getPixel(loc.first, loc.second);
    int v = d % 64;

    pixel->r = (pixel->r & 0xFC) | ((v >> 4) & 0x3);
    pixel->g = (pixel->g & 0xFC) | ((v >> 2) & 0x3);
    pixel->b = (pixel->b & 0xFC) | (v & 0x3);
}

PNG TreasureMap::RenderMap() {
    PNG result = base;
    int width = result.width();
    int height = result.height();

    vector<vector<bool>> visited(width, vector<bool>(height, false));
    vector<vector<int>> distance(width, vector<int>(height, 0));
    Queue<pair<int, int>> pixelQueue;

    visited[start.first][start.second] = true;
    distance[start.first][start.second] = 0;
    SetLOB(result, start, 0);
    pixelQueue.Enqueue(start);

    while (!pixelQueue.IsEmpty()) {
        pair<int, int> curr = pixelQueue.Dequeue();
        vector<pair<int, int>> neighbours = Neighbours(curr);

        for (pair<int, int> neighbour : neighbours) {
            if (Good(visited, curr, neighbour)) {
                visited[neighbour.first][neighbour.second] = true;
                distance[neighbour.first][neighbour.second] = distance[curr.first][curr.second] + 1;
                SetLOB(result, neighbour, distance[neighbour.first][neighbour.second]);
                pixelQueue.Enqueue(neighbour);
            }
        }
    }

	return result;
}


PNG TreasureMap::RenderMaze() {
	PNG result = base;
    int width = result.width();
    int height = result.height();

    vector<vector<bool>> visited(width, vector<bool>(height, false));
    Queue<pair<int, int>> pixelQueue;

    visited[start.first][start.second] = true;
    SetGrey(result, start);
    pixelQueue.Enqueue(start);

    while (!pixelQueue.IsEmpty()) {
        pair<int, int> curr = pixelQueue.Dequeue();
        vector<pair<int, int>> neighbours = Neighbours(curr);

        for (pair<int, int> neighbour : neighbours) {
            if (Good(visited, curr, neighbour)) {
                visited[neighbour.first][neighbour.second] = true;
                SetGrey(result, neighbour);
                pixelQueue.Enqueue(neighbour);
            }
        }
    }

    for (int i = start.first - 3; i <= start.first + 3; i++) {
        for (int j = start.second - 3; j <= start.second + 3; j++) {
            if (i >= 0 && i < width && j >= 0 && j < height) {
                RGBAPixel* pixel = result.getPixel(i, j);
                pixel->r = 255;
                pixel->g = 0;
                pixel->b = 0;
            }
        }
    }

	return result;
}

bool TreasureMap::Good(vector<vector<bool>>& v, pair<int, int> curr, pair<int, int> next) {
	if (next.first < 0 || next.first >= (int)base.width() || next.second < 0 || next.second >= (int)base.height()) {
        return false;
    }

    if (v[next.first][next.second]) {
        return false;
    }

    RGBAPixel* startPixel = maze.getPixel(start.first, start.second);
    RGBAPixel* nextPixel = maze.getPixel(next.first, next.second);

	return *startPixel == *nextPixel;
}

vector<pair<int, int>> TreasureMap::Neighbours(pair<int, int> curr) {
	vector<pair<int, int>> v;
    v.push_back(make_pair(curr.first - 1, curr.second));
    v.push_back(make_pair(curr.first, curr.second + 1));
    v.push_back(make_pair(curr.first + 1, curr.second));
    v.push_back(make_pair(curr.first, curr.second - 1));

	return v;
}

/***********************************************
* IF YOU DECLARED ANY ADDITIONAL PRIVATE       *
* FUNCTIONS IN treasuremap-private.h, COMPLETE *
* THEIR IMPLEMENTATIONS BELOW                  *
***********************************************/
