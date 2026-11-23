#include <vector>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

void grayscale(vector<int> &originalPixels)
{
    for (int i = 0; i < originalPixels.size(); i += 3)
    {
        int total = 0;
        total += originalPixels[i];
        total += originalPixels[i + 1];
        total += originalPixels[i + 2];

        int average = total / 3;

        originalPixels[i] = average;
        originalPixels[i + 1] = average;
        originalPixels[i + 2] = average;
    }
}

void invert(vector<int> &originalPixels)
{
    for (int i = 0; i < originalPixels.size(); i ++)
    {
        originalPixels[i] = 255 - originalPixels[i];
    }
}

void blur(vector<int> &originalPixels, int height, int width, bool smooth, int strength = 1)
{
    // Variables
    int rAvg, gAvg, bAvg, pixelsChecked;
    int curX, curY, newX, newY, pos, weight;

    vector<int> pixelsCopy = originalPixels; // Creates a copy of the pixels so not to overwrite values it will need to check later

    // Checks for negative strength input
    if(strength < 0)
        strength = 0;

    // Loops through all the pixels
    for (int i = 0; i < originalPixels.size(); i += 3)
    {
        rAvg = 0;
        gAvg = 0;
        bAvg = 0;
        pixelsChecked = 0;

        curY = (i / 3) / width;
        curX = (i / 3) - curY * width;

        for(int y = -strength; y <= strength; y++) // Calculate the averages of an area of pixels (the size is determined by strength)
        {
            newY = curY + y;
            if(newY >= 0 && newY < height)
            {
                for(int x = -strength; x <= strength; x++)
                {
                    newX = curX + x;
                    if(newX >= 0 && newX < width)
                    {
                        // Calculate where in the vector to check
                        pos = (newY * width + newX) * 3;

                        // Check if performing a smooth blur
                        if(smooth)
                            weight = ((strength * 2) - (abs(x) + abs(y))) + 1;
                        else
                            weight = 1;

                        // Add to the averages, more with weight
                        rAvg += pixelsCopy[pos] * weight;
                        gAvg += pixelsCopy[pos + 1] * weight;
                        bAvg += pixelsCopy[pos + 2] * weight;
                        pixelsChecked += weight;
                    }
                }
            }
        }
        // Calculate the averages
        rAvg /= pixelsChecked;
        gAvg /= pixelsChecked;
        bAvg /= pixelsChecked;

        // Set the pixel's rgb values
        originalPixels[i] = rAvg;
        originalPixels[i + 1] = gAvg;
        originalPixels[i + 2] = bAvg;
    }
}

void noise(vector<int> &originalPixels)
{
    for (int i = 0; i < originalPixels.size(); i++)
    {
        originalPixels[i] = max(originalPixels[i] - (rand() % 100), 0);
    }
}

int main()
{
    ifstream inputImage("dsuPPM.ppm");
    if(!inputImage)
    {
        cerr << "could not open \n";
        return 1;
    }

    string buffer;
    inputImage >> buffer;
    if(buffer != "P3")
    {
        cerr << "missing P3 header, or not an ASCII PPM \n";
        return 1;
    }

    int height;
    int width;
    int colorSize;
    inputImage >> width;
    inputImage >> height;
    inputImage >> colorSize;
    
    cout<< width  << "\n" << height << "\n" << colorSize << "\n";

    vector<int> originalPixels;
    int newPixel;
    while (inputImage >> newPixel)
    {
        originalPixels.push_back(newPixel);
    }
    inputImage.close();

    if(originalPixels.size() % 3 != 0 || originalPixels.size() != width * height * 3)
    {
        cerr << "malformed pixel size \n";
        return 1;
    }


    ofstream image("blurTest.ppm");

    image << "P3\n" << width << " " << height << "\n255\n";

    blur(originalPixels, height, width, true, 30);
    //invert(originalPixels);
    //grayscale(originalPixels);
    //noise(originalPixels);

    for(int i = 0; i < originalPixels.size(); i += 3)
    {
        image << originalPixels[i] << " " << originalPixels[i + 1] << " " << originalPixels[i + 2] << "\n";
    }

    image.close();


}