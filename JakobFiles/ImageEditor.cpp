#include <vector>
#include <iostream>
#include <fstream>
#include <cstdlib>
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

void blur(vector<int> &originalPixels)
{
    int blurSize = 200;
    for (int i = 0; i < originalPixels.size(); i += blurSize)
    {
        int rAvg = 0;
        int gAvg = 0;
        int bAvg = 0;

        for(int x = 0; x < blurSize; x++) // Calculate the averages
        {
            if(x % 3 == 0)
            {
                rAvg += originalPixels[i + x];
            }
            if(x % 3 == 1)
            {
                gAvg += originalPixels[i + x];
            }
            if(x % 3 == 2)
            {
                bAvg += originalPixels[i + x];
            }
        }
        rAvg = rAvg / (blurSize / 3);
        gAvg = gAvg / (blurSize / 3);
        bAvg = bAvg / (blurSize / 3);

        for(int x = 0; x < blurSize; x++)
        {
            if(x % 3 == 0)
            {
                originalPixels[i + x] = rAvg;
            }
            if(x % 3 == 1)
            {
                originalPixels[i + x] = gAvg;
            }
            if(x % 3 == 2)
            {
                originalPixels[i + x] = bAvg;
            }
        }
        
        
    }
}

void noise(vector<int> &originalPixels)
{
    for (int i = 0; i < originalPixels.size(); i++)
    {
        originalPixels[i] = (originalPixels[i] - (rand() % 100)) % 255;
    }
}

int main()
{

    ifstream inputImage("dsuPPM.ppm");
    if(!inputImage)
    {
        cout << "could not open \n";
        return 1;
    }
    inputImage.ignore(); inputImage.ignore(); inputImage.ignore();
    int height;
    int width;
    int colorSize;
    inputImage >> height;
    inputImage >> width;
    inputImage >> colorSize;
    
    cout<< height  << "\n" << width << "\n" << colorSize << "\n";

    vector<int> originalPixels;
    int newPixel;
    while (inputImage >> newPixel)
    {
        originalPixels.push_back(newPixel);
    }
    inputImage.close();


    ofstream image("blurTest.ppm");

    image << "P3\n" << height << " " << width << "\n255\n";


    //blur(originalPixels);
    //invert(originalPixels);
    //grayscale(originalPixels);
    noise(originalPixels);

    for(int i = 0; i < originalPixels.size(); i += 3)
    {
        image << originalPixels[i] << " " << originalPixels[i + 1] << " " << originalPixels[i + 2] << "\n";
    }

    image.close();


}