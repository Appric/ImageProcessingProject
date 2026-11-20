#include <vector>
#include <iostream>
#include <fstream>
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

void blur(vector<int> &originalPixels) // doesn't work
{
    for (int i = 0; i < originalPixels.size(); i += 12)
    {
        int rAvg = 0;
        int gAvg = 0;
        int bAvg = 0;

        for(int x = 0; x < 12; x++)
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


    ofstream image("dsuOutput.ppm");

    image << "P3\n" << height << " " << width << "\n255\n";


    grayscale(originalPixels);
    invert(originalPixels);

    for(int i = 0; i < originalPixels.size(); i += 3)
    {
        image << originalPixels[i] << " " << originalPixels[i + 1] << " " << originalPixels[i + 2] << "\n";
    }

    image.close();


}