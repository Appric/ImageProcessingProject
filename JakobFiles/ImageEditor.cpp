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

void blur2(vector<int> &originalPixels, int width, int height)
{
    vector<int> copy = originalPixels; 

    //width = height; //height and width were swapped
    int blurSize = 3;
    int count = 1;
    for (int i = 0; i < originalPixels.size(); i += blurSize)
    {
        int rAvg = 0;
        int gAvg = 0;
        int bAvg = 0;
        count = 1;
        for(int x = 0; x < blurSize; x++) // Calculate the averages
        {
            if(x % 3 == 0)
            {   
                rAvg += originalPixels[i];
                if(i + 3 < originalPixels.size()){
                    rAvg += originalPixels[i + 3]; //right
                    count++;
                }
                if(i - 3 >= 0){
                    rAvg += originalPixels[i-3]; //left
                    count++;
                }
                if(i - (width * 3) >= 0){
                    rAvg += originalPixels[i - (width * 3)]; //up
                    count++;
                }
                if(i + (width * 3) < originalPixels.size()){
                    rAvg += originalPixels[i + (width * 3)]; //below
                    count++;
                }
                if(i - (width * 3) - 3 >= 0){
                    rAvg += originalPixels[i - (width * 3) - 3]; // up left
                    count++;
                }
                if(i - (width * 3) + 3 >= 0){
                    rAvg += originalPixels[i - (width * 3) + 3]; // up right
                    count++;
                }
                if(i + (width * 3) - 3 < originalPixels.size()){
                    rAvg += originalPixels[i + (width * 3) - 3]; // down left
                    count++;
                }
                if(i + (width * 3) + 3 < originalPixels.size()){
                    rAvg += originalPixels[i + (width * 3) + 3]; // down right
                    count++;
                }

            }
            if(x % 3 == 1)
            {
                gAvg += originalPixels[i + 1];
                if(i + 3 < originalPixels.size()){
                    gAvg += originalPixels[i + 3 + 1]; //right
                }
                if(i - 3 >= 0){
                    gAvg += originalPixels[i-3 + 1]; //left
                }
                if(i - (width * 3) >= 0){
                    gAvg += originalPixels[i - (width * 3) + 1]; //up
                }
                if(i + (width * 3) < originalPixels.size()){
                    gAvg += originalPixels[i + (width * 3) + 1]; //below
                }
                if(i - (width * 3) - 3 >= 0){
                    gAvg += originalPixels[i - (width * 3) - 3 + 1]; // up left
                }
                if(i - (width * 3) + 3 >= 0){
                    gAvg += originalPixels[i - (width * 3) + 3 + 1]; // up right
                }
                if(i + (width * 3) - 3 < originalPixels.size()){
                    gAvg += originalPixels[i + (width * 3) - 3 + 1]; // down left
                }
                if(i + (width * 3) + 3 < originalPixels.size()){
                    gAvg += originalPixels[i + (width * 3) + 3 + 1]; // down right
                }
            }
            if(x % 3 == 2)
            {
                bAvg += originalPixels[i + 2];
                if(i + 3 < originalPixels.size()){
                    bAvg += originalPixels[i + 3 + 2]; //right
                }
                if(i - 3 >= 0){
                    bAvg += originalPixels[i-3 + 2]; //left
                }
                if(i - (width * 3) >= 0){
                    bAvg += originalPixels[i - (width * 3) + 2]; //up
                }
                if(i + (width * 3) < originalPixels.size()){
                    bAvg += originalPixels[i + (width * 3) + 2]; //below
                }
                if(i - (width * 3) - 3 >= 0){
                    bAvg += originalPixels[i - (width * 3) - 3 + 2]; // up left
                }
                if(i - (width * 3) + 3 >= 0){
                    bAvg += originalPixels[i - (width * 3) + 3 + 2]; // up right
                }
                if(i + (width * 3) - 3 < originalPixels.size()){
                    bAvg += originalPixels[i + (width * 3) - 3 + 2]; // down left
                }
                if(i + (width * 3) + 3 < originalPixels.size()){
                    bAvg += originalPixels[i + (width * 3) + 3 + 2]; // down right
                }
            }
        }

        // rAvg = rAvg / (blurSize / 3);
        // gAvg = gAvg / (blurSize / 3);
        // bAvg = bAvg / (blurSize / 3);

        // rAvg = rAvg / count;
        // gAvg = gAvg / count;
        // bAvg = bAvg / count;

        copy[i] = rAvg / count;
        copy[i + 1] = gAvg / count;
        copy[i + 2] = bAvg / count;

    }

    originalPixels = copy; //copy over vector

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


    ofstream image("blurTest.ppm");

    image << "P3\n" << width << " " << height << "\n255\n";



    for(int i = 0; i < 20; i++){
        blur2(originalPixels, width, height);
    }
    //invert(originalPixels);
    //grayscale(originalPixels);

    for(int i = 0; i < originalPixels.size(); i += 3)
    {
        image << originalPixels[i] << " " << originalPixels[i + 1] << " " << originalPixels[i + 2] << "\n";
    }

    image.close();


}