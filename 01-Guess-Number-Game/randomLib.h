#pragma once

#include <cstdlib>  
#include <ctime>    

namespace random
{
    inline void Init()
    {
        static bool initialized = false;
        if (!initialized)
        {
            srand((unsigned)time(NULL));
            initialized = true;
        }
    }

    inline int GetRandomNumber(int min, int max)
    {
        return min + (rand() % (max - min + 1));

        //or return rand() % (To - From + 1) + From;
    }

    inline bool GetRandomBool()
    {
        return rand() % 2 == 0;
    }

    inline double GetRandomDouble(double min, double max)
    {
        return min + (rand() / (double)RAND_MAX) * (max - min);
    }

    inline char GetRandomLowerChar()
    {
        return 'a' + rand() % 26;
    }

    inline char GetRandomUpperChar()
    {
        return 'A' + rand() % 26;
    }

    inline void FillArrayWithRandomNumbers(int arr[], int size, int min, int max)
    {
        for (int i = 0; i < size; i++)
        {
            arr[i] = GetRandomNumber(min, max);
        }
    }

}