#include <vector>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <queue>

using namespace std;

void grayscale(vector<int> &originalPixels)
{
    int size = originalPixels.size();
    int *pixels = originalPixels.data();
    
    #pragma acc parallel loop copy(pixels[0:size])
    for (int i = 0; i < size; i += 3)
    {
        int total = 0;
        total += pixels[i];
        total += pixels[i + 1];
        total += pixels[i + 2];

        int average = total / 3;

        pixels[i] = average;
        pixels[i + 1] = average;
        pixels[i + 2] = average;
    }
}

void invert(vector<int> &originalPixels)
{
    int size = originalPixels.size();
    int *pixels = originalPixels.data();
    
    #pragma acc parallel loop copy(pixels[0:size])
    for (int i = 0; i < size; i ++)
    {
        pixels[i] = 255 - pixels[i];
    }
}

void blur(vector<int> &originalPixels, int height, int width, bool smooth = false, int strength = 1)
{
    // Variables
    int rAvg, gAvg, bAvg, pixelsChecked;
    int curX, curY, newX, newY, pos, weight;

    vector<int> pixelsCopy = originalPixels; // Creates a copy of the pixels so not to overwrite values it will need to check later

    // Checks for negative strength input
    if(strength < 0)
        strength = 0;

    // Extract raw pointers and get vector information
    int* pixPtr = originalPixels.data();
    int* cpyPtr = pixelsCopy.data();
    int size = originalPixels.size();

    // Loops through all the pixels
    #pragma acc parallel loop copyin(cpyPtr[0:size]) copyout(pixPtr[0:size]) private(rAvg, gAvg, bAvg, pixelsChecked, curY, curX, newX, newY, pos, weight)
    for (int i = 0; i < size; i += 3)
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
                        rAvg += cpyPtr[pos] * weight;
                        gAvg += cpyPtr[pos + 1] * weight;
                        bAvg += cpyPtr[pos + 2] * weight;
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
        pixPtr[i] = rAvg;
        pixPtr[i + 1] = gAvg;
        pixPtr[i + 2] = bAvg;
    }
}

void noise(vector<int> &originalPixels, int strength)
{
    int size = originalPixels.size();
    int *pixels = originalPixels.data();
    
    #pragma acc parallel loop copy(pixels[0:size])
    for (int i = 0; i < size; i++)
    {
        int positiveOrNegative = rand() % 2;
        if(positiveOrNegative == 0)
        {
            pixels[i] = min(pixels[i] + (rand() % strength), 255);
        }
        else
        {
            pixels[i] = max(pixels[i] - (rand() % strength), 0);
        }
        
    }
}


void blur2(vector<int> &originalPixels, int width)
{
    vector<int> copy = originalPixels; 

    //width = height; //height and width were swapped
    int blurSize = 3;
    int count = 1;
    int size = originalPixels.size();
    int* copyPtr = copy.data();
    int *pixels = originalPixels.data();
    
    #pragma acc parallel loop copy(pixels[0:size])
    for (int i = 0; i < size; i += blurSize)
    {
        int rAvg = 0;
        int gAvg = 0;
        int bAvg = 0;
        count = 1;
        for(int x = 0; x < blurSize; x++) // Calculate the averages
        {
            if(x % 3 == 0)
            {   
                rAvg += pixels[i];
                if(i + 3 < size){
                    rAvg += pixels[i + 3]; //right
                    count++;
                }
                if(i - 3 >= 0){
                    rAvg += pixels[i-3]; //left
                    count++;
                }
                if(i - (width * 3) >= 0){
                    rAvg += pixels[i - (width * 3)]; //up
                    count++;
                }
                if(i + (width * 3) < size){
                    rAvg += pixels[i + (width * 3)]; //below
                    count++;
                }
                if(i - (width * 3) - 3 >= 0){
                    rAvg += pixels[i - (width * 3) - 3]; // up left
                    count++;
                }
                if(i - (width * 3) + 3 >= 0){
                    rAvg += pixels[i - (width * 3) + 3]; // up right
                    count++;
                }
                if(i + (width * 3) - 3 < size){
                    rAvg += pixels[i + (width * 3) - 3]; // down left
                    count++;
                }
                if(i + (width * 3) + 3 < size){
                    rAvg += pixels[i + (width * 3) + 3]; // down right
                    count++;
                }

            }
            if(x % 3 == 1)
            {
                gAvg += pixels[i + 1];
                if(i + 3 < size){
                    gAvg += pixels[i + 3 + 1]; //right
                }
                if(i - 3 >= 0){
                    gAvg += pixels[i-3 + 1]; //left
                }
                if(i - (width * 3) >= 0){
                    gAvg += pixels[i - (width * 3) + 1]; //up
                }
                if(i + (width * 3) < size){
                    gAvg += pixels[i + (width * 3) + 1]; //below
                }
                if(i - (width * 3) - 3 >= 0){
                    gAvg += pixels[i - (width * 3) - 3 + 1]; // up left
                }
                if(i - (width * 3) + 3 >= 0){
                    gAvg += pixels[i - (width * 3) + 3 + 1]; // up right
                }
                if(i + (width * 3) - 3 < size){
                    gAvg += pixels[i + (width * 3) - 3 + 1]; // down left
                }
                if(i + (width * 3) + 3 < size){
                    gAvg += pixels[i + (width * 3) + 3 + 1]; // down right
                }
            }
            if(x % 3 == 2)
            {
                bAvg += pixels[i + 2];
                if(i + 3 < size){
                    bAvg += pixels[i + 3 + 2]; //right
                }
                if(i - 3 >= 0){
                    bAvg += pixels[i-3 + 2]; //left
                }
                if(i - (width * 3) >= 0){
                    bAvg += pixels[i - (width * 3) + 2]; //up
                }
                if(i + (width * 3) < size){
                    bAvg += pixels[i + (width * 3) + 2]; //below
                }
                if(i - (width * 3) - 3 >= 0){
                    bAvg += pixels[i - (width * 3) - 3 + 2]; // up left
                }
                if(i - (width * 3) + 3 >= 0){
                    bAvg += pixels[i - (width * 3) + 3 + 2]; // up right
                }
                if(i + (width * 3) - 3 < size){
                    bAvg += pixels[i + (width * 3) - 3 + 2]; // down left
                }
                if(i + (width * 3) + 3 < size){
                    bAvg += pixels[i + (width * 3) + 3 + 2]; // down right
                }
            }
        }

        // rAvg = rAvg / (blurSize / 3);
        // gAvg = gAvg / (blurSize / 3);
        // bAvg = bAvg / (blurSize / 3);

        // rAvg = rAvg / count;
        // gAvg = gAvg / count;
        // bAvg = bAvg / count;

        copyPtr[i] = rAvg / count;
        copyPtr[i + 1] = gAvg / count;
        copyPtr[i + 2] = bAvg / count;

    }

    originalPixels = copy; //copy over vector

}

void pixelMax(vector<int> &originalPixels){
    int size = originalPixels.size();
    int *pixels = originalPixels.data();
    
    #pragma acc parallel loop copy(pixels[0:size])
    for(int i = 0; i < size; i += 3){\
        int tempRGB = 0;
        if(pixels[i] >= pixels[i+1]){
            int tempRGB = pixels[i]; //red is highest
        }
        else{
            tempRGB = pixels[i + 1]; //green is highest
        }
        if(tempRGB <= pixels[i+2]){
            tempRGB = pixels[i+2]; //blue is highest
        }

        if(pixels[i] != tempRGB){
            pixels[i] = 0;
        }
        else{
            //pixels[i] = 255;
        }
        if(pixels[i+1] != tempRGB){
            pixels[i+1] = 0;
        }
        else{
            //pixels[i+1] = 255;
        }
        if(pixels[i+2] != tempRGB){
            pixels[i+2] = 0;
        }
        else{
            //pixels[i+2] = 255;
        }
    }
}

void sepia(vector<int> &originalPixels)
{
    int size = originalPixels.size();
    int *pixels = originalPixels.data();

    #pragma acc parralel loop copy (pixels[0:size])
    for (int i = 0; i < size; i+= 3)
    {
        int r = pixels[i];
        int g = pixels[i+1];
        int b = pixels[i+2];

        //rgb val calc // https://www.w3.org/TR/filter-effects-1/#sepiaEquivalent
        int nr = 0.393 * r + 0.769 * g + 0.189 * b;
        int ng = 0.349 * r + 0.686 * g + 0.168 * b;
        int nb = 0.272 * r + 0.534 * g + 0.131 * b;

        //limiting
        if (nr > 255) nr = 255;
        if (ng > 255) ng = 255;
        if (nb > 255) nb = 255;
        //update
        pixels[i] = nr;
        pixels[i+1] = ng;
        pixels[i+2] = nb;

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


    //ofstream image("blurTest.ppm");
    ofstream image("output.ppm");

    image << "P3\n" << width << " " << height << "\n255\n";

    int input = 1;
    int strengthInput, smoothInput, numBlurs;
    vector<int> commands;
    queue<int> args;

    while(input > 0 && input < 8)
    {
        cout << "What would you like to do to the image? \n";
        cout << "1. Blur Method 1\n";
        cout << "2. Blur Method 2 \n";
        cout << "3. Invert \n";
        cout << "4. Grayscale \n";
        cout << "5. Sepia \n";
        cout << "6. Noise \n";
        cout << "7. Pixel Max \n";
        cout << "Press anything else to begin edits. \n";
        cin >> input;
        commands.push_back(input);

        switch(input)
        {
            case 1:
                smoothInput = 0;
                cout << "Would you like a smooth blur? (1 for yes, 0 for no) \n";
                cin >> smoothInput;
                args.push(smoothInput);

                strengthInput = 0;
                cout << "What strength would you like the blur to be? (1-100) \n";
                cin >> strengthInput;
                args.push(strengthInput);
                
                break;
            case 2:
                numBlurs = 0;
                cout << "How many times would you like to blur the image? (1-100) \n";
                cin >> numBlurs;
                args.push(numBlurs);

                break;
            case 6:
                strengthInput = 0;
                cout << "What strength would you like the noise to be? (1-200) \n";
                cin >> strengthInput;
                args.push(strengthInput);

                break;
        }
    }

    auto start = chrono::steady_clock::now();
    
    for(int i = 0; i < commands.size(); i++)
    {
        if(commands[i] == 1)
        {
            int smoothInput = args.front();
            args.pop();

            int strengthInput = args.front();
            args.pop();

            blur(originalPixels, height, width, smoothInput, strengthInput);
        }
        else if(commands[i] == 2)
        {
            int numBlurs = args.front();
            args.pop();

            for(int j = 0; j < numBlurs; j++)
            {
                blur2(originalPixels, width);
            }
        }
        else if(commands[i] == 3)
        {
            invert(originalPixels);
        }
        else if(commands[i] == 4)
        {
            grayscale(originalPixels);
        }
        else if(commands[i] == 5)
        {
            sepia(originalPixels);
        }
        else if(commands[i] == 6)
        {
            int strengthInput = args.front();
            args.pop();

            noise(originalPixels, strengthInput);
        }
        else if(commands[i] == 7)
        {
            pixelMax(originalPixels);
        }
    }

    auto end = chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    cout << "Edits took: " << duration.count() << " milliseconds or " << std::chrono::duration_cast<std::chrono::seconds>(duration).count() << " seconds." << endl;

    // Write originalPixels to the output file
    for(int i = 0; i < originalPixels.size(); i += 3)
    {
        image << originalPixels[i] << " " << originalPixels[i + 1] << " " << originalPixels[i + 2] << "\n";
    }

    image.close();

    cout << "File closed." << endl;
}