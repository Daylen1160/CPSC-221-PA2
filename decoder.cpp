/**
 * @file decoder.cpp
 * @description Implementations for PA2, Decoder class
 * @author (your CWLs)
**/

#include "decoder.h"
#include "queue.h"
#include "stack.h"
using namespace std;

Decoder::Decoder(const PNG & tm, pair<int, int> s) : start(s), mapImg(tm) {
    int width = mapImg.width();
    int height = mapImg.height();

    vector<vector<bool>> visited(width, vector<bool>(height, false));
    vector<vector<int>> dist(width, vector<int>(height, 0));
    vector<vector<pair<int, int>>> parent(width, vector<pair<int, int>>(height, {-1, -1}));

    Queue<pair<int, int>> pixelQueue;

    visited[start.first][start.second] = true;
    dist[start.first][start.second] = 0;
    pixelQueue.Enqueue(start);

    pair<int, int> furthestPoint = start;
    int maxDist = 0;

    while (!pixelQueue.IsEmpty()) {
        pair<int, int> curr = pixelQueue.Dequeue();
        vector<pair<int, int>> neighbours = Neighbours(curr);
        
        for (pair<int, int> neighbour : neighbours) {
            if (Good(visited, dist, curr, neighbour)) {
                visited[neighbour.first][neighbour.second] = true;
                dist[neighbour.first][neighbour.second] = dist[curr.first][curr.second] + 1;
                parent[neighbour.first][neighbour.second] = curr;
                pixelQueue.Enqueue(neighbour);

                if (dist[neighbour.first][neighbour.second] >= maxDist) {
                    maxDist = dist[neighbour.first][neighbour.second];
                    furthestPoint = neighbour;
                }
            }
        }
    }

    Stack<pair<int, int>> path;
    pair<int, int> curr = furthestPoint;
    while (curr != make_pair(-1, -1)) {
        path.Push(curr);
        curr = parent[curr.first][curr.second];
    }

    while (!path.IsEmpty()) {
        pathPts.push_back(path.Pop());
    }
}

PNG Decoder::RenderSolution(){
    PNG result = mapImg;
    for (auto p : pathPts) {
        RGBAPixel* pix = result.getPixel(p.first, p.second);
        pix->r = 255;
        pix->g = 0;
        pix->b = 0;
    }

    return result;
}

PNG Decoder::RenderMaze(){
    PNG result = mapImg;
    int width = result.width();
    int height = result.height();

    vector<vector<bool>> visited(width, vector<bool>(height, false));
    vector<vector<int>> distance(width, vector<int>(height, 0));
    Queue<pair<int, int>> pixelQueue;

    visited[start.first][start.second] = true;
    distance[start.first][start.second] = 0;
    SetGrey(result, start);
    pixelQueue.Enqueue(start);

    while (!pixelQueue.IsEmpty()) {
        pair<int, int> curr = pixelQueue.Dequeue();
        vector<pair<int, int>> neighbours = Neighbours(curr);

        for (pair<int, int> neighbour : neighbours) {
            if (Good(visited, distance, curr, neighbour)) {
                visited[neighbour.first][neighbour.second] = true;
                distance[neighbour.first][neighbour.second] = distance[curr.first][curr.second] + 1;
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

void Decoder::SetGrey(PNG& im, pair<int, int> loc){
    RGBAPixel* pixel = im.getPixel(loc.first, loc.second);
    pixel->r = 2 * (pixel->r / 4);
    pixel->g = 2 * (pixel->g / 4);
    pixel->b = 2 * (pixel->b / 4);
}

pair<int, int> Decoder::FindSpot(){
    return pathPts.back();
}

int Decoder::PathLength(){
    return pathPts.size();
}

bool Decoder::Good(vector<vector<bool>>& v, vector<vector<int>>& d, pair<int, int> curr, pair<int, int> next){
    if (next.first < 0 || next.first >= (int)mapImg.width() || next.second < 0 || next.second >= (int)mapImg.height()) {
        return false;
    }

    if (v[next.first][next.second]) {
        return false;
    }

    return Compare(*mapImg.getPixel(next.first, next.second), d[curr.first][curr.second]);
}

vector<pair<int, int>> Decoder::Neighbours(pair<int, int> curr) {
    vector<pair<int, int>> v;
    v.push_back({curr.first - 1, curr.second});
    v.push_back({curr.first, curr.second + 1});
    v.push_back({curr.first + 1, curr.second});
    v.push_back({curr.first, curr.second - 1});
    return v;
}

bool Decoder::Compare(RGBAPixel p, int d){
    int rBits = (p.r & 0x3) << 4;
    int gBits = (p.g & 0x3) << 2;
    int bBits = (p.b & 0x3);
    int val = rBits | gBits | bBits;

    return val == (d + 1) % 64;
}

/*******************************************
* IF YOU DECLARED ANY ADDITIONAL PRIVATE   *
* FUNCTIONS IN decoder-private.h, COMPLETE *
* THEIR IMPLEMENTATIONS BELOW              *
*******************************************/

