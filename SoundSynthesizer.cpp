// SoundSynthesizer.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "olcNoiseMaker.h"

std::atomic<double> dFrequencyOutput = 0.0;

double MakeNoise(double dTime)
{
    double dOutput = sin(dTime * dFrequencyOutput * 2.0 * 3.1415920);

    return dOutput * 0.5;
    /*if (dOutput > 0.0)
    {
        return  0.2;
    }
    else
        return -0.2;*/
}

int main()
{
    std::wcout << "Hello, Sound Synthesizer!" << std::endl;

    // Get All sound Hardware
    vector<wstring> devices = olcNoiseMaker<short>::Enumerate();

    // Display list of devices
    for (const auto device : devices) wcout << "Found Input Device: " << device << " \n";

    // Create Sound Machine
    olcNoiseMaker<short>sound(devices[0], 44100, 1, 8, 512);

    // Link Noise Function with Noise Maker class
    sound.SetUserFunction(MakeNoise);

    double dOctaveBaseFrequency = 110.0; // A2
    double d12thRootOf2 = pow(2.0, 1.0 / 12.0);

    while (1)
    {
        // Add a keyboard

        bool bKeyPressed = false;
        for (size_t k = 0; k < 15; k++)
        {
            if (GetAsyncKeyState((unsigned char)("ZSXCFVGBNJMK\xbcL\xbe"[k])) & 0x8000)
            {
                dFrequencyOutput = dOctaveBaseFrequency * pow(d12thRootOf2, k);
                bKeyPressed = true;

            }
        }

        if (!bKeyPressed)
        {
            dFrequencyOutput = 0.0;
        }
    }

    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
