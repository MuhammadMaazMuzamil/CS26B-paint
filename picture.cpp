// Roll No.: BSCS26052

#include "picture.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

const int FONT[65][7][5] = {
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 1, 0, 0},
        {0, 1, 1, 0, 0},
        {1, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 1, 0},
        {1, 0, 1, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 0, 1, 0, 0},
        {1, 0, 0, 1, 0},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 1, 0, 1, 1},
        {1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0},
        {1, 0, 1, 0, 0},
        {1, 0, 0, 1, 0},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0}
    },
    {
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 1},
        {0, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 1, 1, 1},
        {0, 1, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0}
    },
    {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 1, 0}
    },
    {
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 1, 0},
        {1, 0, 1, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 0, 1, 0, 0},
        {1, 0, 0, 1, 0}
    },
    {
        {0, 1, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 1},
        {0, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 1},
        {1, 0, 0, 0, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0},
        {1, 0, 0, 0, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0},
        {1, 1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1}
    }
};

const int MAX_HISTORY = 10;
Picture undo_stack[MAX_HISTORY];
Picture redo_stack[MAX_HISTORY];
int undo_top = 0;
int redo_top = 0;

const int MAX_PIX = 1000 * 1000;
int ff_x[MAX_PIX];
int ff_y[MAX_PIX];

void copy_picture(Picture& img, Picture& copy) {
    copy.W = img.W;
    copy.H = img.H;
    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            copy.pic[r][c][0] = img.pic[r][c][0];
            copy.pic[r][c][1] = img.pic[r][c][1];
            copy.pic[r][c][2] = img.pic[r][c][2];
            c++;
        }
        r++;
    }
}

void save_undo(Picture& img) {
    if (undo_top == MAX_HISTORY) {
        int i = 1;
        while (i < MAX_HISTORY) {
            copy_picture(undo_stack[i], undo_stack[i - 1]);
            i++;
        }
        undo_top = MAX_HISTORY - 1;
    }
    copy_picture(img, undo_stack[undo_top]);
    undo_top++;
    redo_top = 0;
}

void undo(Picture& img) {
    if (undo_top == 0) {
        cout << "Nothing to undo." << endl;
        return;
    }
    if (redo_top < MAX_HISTORY) {
        copy_picture(img, redo_stack[redo_top]);
        redo_top++;
    }
    undo_top--;
    copy_picture(undo_stack[undo_top], img);
    cout << "Undo applied." << endl;
}

void redo(Picture& img) {
    if (redo_top == 0) {
        cout << "Nothing to redo." << endl;
        return;
    }
    if (undo_top < MAX_HISTORY) {
        copy_picture(img, undo_stack[undo_top]);
        undo_top++;
    }
    redo_top--;
    copy_picture(redo_stack[redo_top], img);
    cout << "Redo applied." << endl;
}

void red(Picture &img){
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            int v = img.pic[row][col][0] + 80;
            if (v > 255) {
                v = 255;
            }
            img.pic[row][col][0] = v;
            col++;
        }
        row++;
    }
    cout << "Red filter applied to the image." << endl;
}

void grey(Picture &img){
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            int R = img.pic[row][col][0];
            int G = img.pic[row][col][1];
            int B = img.pic[row][col][2];
            int sum = R + G + B;
            int grey = sum / 3;
            img.pic[row][col][0] = grey;
            img.pic[row][col][1] = grey;
            img.pic[row][col][2] = grey;
            col++;
        }
        row++;
    }
    cout << "Grey filter applied to the image." << endl;
}

void tint(Picture &img, int r, int g, int b){
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            int R = img.pic[row][col][0] + r;
            if (R > 255) R = 255;
            if (R < 0) R = 0;
            img.pic[row][col][0] = R;

            int G = img.pic[row][col][1] + g;
            if (G > 255) G = 255;
            if (G < 0) G = 0;
            img.pic[row][col][1] = G;

            int B = img.pic[row][col][2] + b;
            if (B > 255) B = 255;
            if (B < 0) B = 0;
            img.pic[row][col][2] = B;

            col++;
        }
        row++;
    }
    cout << "Tint applied to the image." << endl;
}

void set_pixel(Picture& img, int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int dx = x2 - x1;
    int abs_dx = dx;
    if (dx < 0) {
        abs_dx = -dx;
    }
    int dy = y2 - y1;
    int abs_dy = dy;
    if (dy < 0) {
        abs_dy = -dy;
    }
    int steps;
    if (abs_dx > abs_dy) {
        steps = abs_dx;
    }
    else {
        steps = abs_dy;
    }
    if (steps == 0) {
        set_pixel(img, x1, y1, r, g, b);
        return;
    }

    double inc_x = (double)dx / steps;
    double inc_y = (double)dy / steps;
    double x = x1;
    double y = y1;

    int i = 0;
    while (i <= steps) {
        set_pixel(img, (int)(x + 0.5), (int)(y + 0.5), r, g, b);
        x += inc_x;
        y += inc_y;
        i++;
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    line(img, x1, y1, x2, y1, r, g, b);
    line(img, x1, y1, x1, y2, r, g, b);
    line(img, x2, y1, x2, y2, r, g, b);
    line(img, x1, y2, x2, y2, r, g, b);
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    line(img, x1, y2, x2, y2, r, g, b);
    line(img, x1, y2, ((x1+x2)/2), y1, r, g, b);
    line(img, x2, y2, ((x1+x2)/2), y1, r, g, b);
}

void circle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int radius = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));

    if (radius == 0) {
        set_pixel(img, x1, y1, r, g, b);
        return;
    }

    int y = y1 - radius;
    while (y <= y1 + radius) {
        int x = x1 - radius;
        while ( x <= x1 + radius) {
            int sq_d = ((x - x1) * (x - x1)) + ((y - y1) * (y - y1));
            if (sq_d > ((radius - 1) * (radius - 1)) && sq_d <= (radius * radius)) {
                set_pixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}

void arc(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b) {
    double t = 0.0;
    while (t <= 1.0) {
        double u = 1.0 - t;
        double x = u * u * x1 + 2 * u * t * x2 + t * t * x3;
        double y = u * u * y1 + 2 * u * t * y2 + t * t * y3;
        set_pixel(img, (int)(x + 0.5), (int)(y + 0.5), r, g, b);
        t += 0.001;
    }
}

void shape(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b){
    int type;
    cout << "1: Line    2: Rectangle    3: Triangle\n4: Circle   5: Arc\nEnter your selection: ";
    cin >> type; 
    if (type == 1) {
        line(img, x1, y1, x2, y2, r, g, b);
    }
    else if (type == 2) {
        rectangle(img, x1, y1, x2, y2, r, g, b);
    }
    else if (type == 3) {
        triangle(img, x1, y1, x2, y2, r, g, b);
    }
    else if (type == 4) {
        circle(img, x1, y1, x2, y2, r, g, b);
    }
    else if (type == 5) {
        arc(img, x1, y1, x2, y2, x3, y3, r, g, b);
    }
    else {
        cout << "Invalid type" << endl;
    }
}

void mirror(Picture& img) {
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W / 2) {
            unsigned char temp[3];
            temp[0] = img.pic[row][col][0];
            temp[1] = img.pic[row][col][1];
            temp[2] = img.pic[row][col][2];

            img.pic[row][col][0] = img.pic[row][img.W - 1 - col][0];
            img.pic[row][col][1] = img.pic[row][img.W - 1 - col][1];
            img.pic[row][col][2] = img.pic[row][img.W - 1 - col][2];

            img.pic[row][img.W - 1 - col][0] = temp[0];
            img.pic[row][img.W - 1 - col][1] = temp[1];
            img.pic[row][img.W - 1 - col][2] = temp[2];
            col++;
        }
        row++;
    }
    cout << "Image mirrored." << endl;
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int temp = x1; 
        x1 = x2;
        x2 = temp;
    }
    if (y1 > y2) {
        int temp = y1; 
        y1 = y2; 
        y2 = temp;
    }
    if (x1 < 0) { 
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= img.W) {
        x2 = img.W - 1;
    }
    if (y2 >= img.H) {
        y2 = img.H - 1;
    }

    if (x1 >= x2 || y1 >= y2) {
        cout << "Invalid crop coordinates." << endl;
        return;
    }
    
    int newWidth = x2 - x1 + 1;
    int newHeight = y2 - y1 + 1;

    int row = 0;
    while (row < newHeight) {
        int col = 0;
        while (col < newWidth) {
            img.pic[row][col][0] = img.pic[y1 + row][x1 + col][0];
            img.pic[row][col][1] = img.pic[y1 + row][x1 + col][1];
            img.pic[row][col][2] = img.pic[y1 + row][x1 + col][2];
            col++;
        }
        row++;
    }
    img.W = newWidth;
    img.H = newHeight;
    cout << "Image cropped at coordinates (" << x1 << ", " << y1 << ") to (" << x2 << ", " << y2 << ")." << endl;
}

void border(Picture& img, unsigned char r, unsigned char g, unsigned char b) {
    int thickness = 15;

    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            if (row < thickness || row >= img.H - thickness || col < thickness || col >= img.W - thickness) {
                img.pic[row][col][0] = r;
                img.pic[row][col][1] = g;
                img.pic[row][col][2] = b;
            }
            col++;
        }
        row++;
    }
    cout << "Border applied." << endl;
}

void frame(Picture& img, unsigned char r, unsigned char g, unsigned char b) {
    int thickness = 15;
    int newW = img.W + 2 * thickness;
    int newH = img.H + 2 * thickness;

    if (newW > 1000 || newH > 1000) {
        cout << "Image exceeds 1000x1000." << endl;
        return;
    }

    int row = img.H - 1;
    while (row >= 0) {
        int col = img.W - 1;
        while (col >= 0) {
            img.pic[row + thickness][col + thickness][0] = img.pic[row][col][0];
            img.pic[row + thickness][col + thickness][1] = img.pic[row][col][1];
            img.pic[row + thickness][col + thickness][2] = img.pic[row][col][2];
            col--;
        }
        row--;
    }

    img.W = newW;
    img.H = newH;
    border(img, r, g, b);
    cout << "Frame applied." << endl;
}

void stretch(Picture& img, int newW, int newH) {
    if (newW <= 0 || newH <= 0 || newW > 1000 || newH > 1000) {
        cout << "Invalid dimensions (must be 1 to 1000)." << endl;
        return;
    }

    static Picture temp;
    temp.W = newW;
    temp.H = newH;

    int row = 0;
    while (row < newH) {
        int src_row = (row * img.H) / newH;
        int col = 0;
        while (col < newW) {
            int src_col = (col * img.W) / newW;
            temp.pic[row][col][0] = img.pic[src_row][src_col][0];
            temp.pic[row][col][1] = img.pic[src_row][src_col][1];
            temp.pic[row][col][2] = img.pic[src_row][src_col][2];
            col++;
        }
        row++;
    }

    copy_picture(temp, img);
    cout << "Image stretched to " << newW << "x" << newH << "." << endl;
}

void scale(Picture& img, double factor) {
    if (factor <= 0) {
        cout << "Invalid scale factor." << endl;
        return;
    }

    int newW = (int)(img.W * factor + 0.5);
    int newH = (int)(img.H * factor + 0.5);
    stretch(img, newW, newH);
}

void draw_char(Picture& img, int x, int y, char c, int size, unsigned char r, unsigned char g, unsigned char b) {
    int index = -1;
    if (c >= '0' && c <= '9') {
        index = c - '0';
    } 
    else if (c >= 'A' && c <= 'Z') {
        index = 10 + (c - 'A');
    } 
    else if (c >= 'a' && c <= 'z') {
        index = 36 + (c - 'a');
    }
    else if (c == '.') {
        index = 62;
    }
    else if (c == '-') {
        index = 63;
    }
    else if (c == '_') {
        index = 64;
    }
    else {
        return;
    }

    int row = 0;
    while (row < 7) {
        int col = 0;
        while (col < 5) {
            if (FONT[index][row][col] == 1) {
                int sy = 0;
                while (sy < size) {
                    int sx = 0;
                    while (sx < size) {
                        set_pixel(img, x + col * size + sx, y + row * size + sy, r, g, b);
                        sx++;
                    }
                    sy++;
                }
            }
            col++;
        }
        row++;
    }
}

void text(Picture& img, int x, int y, char msg[], int size, unsigned char r, unsigned char g, unsigned char b) {
    if (size <= 0) {
        cout << "Invalid text size." << endl;
        return;
    }

    int i = 0;
    int curser = x;
    while (msg[i] != '\0') {
        if (msg[i] == ' ') {
            curser += 4 * size;
        } else {
            draw_char(img, curser, y, msg[i], size, r, g, b);
            curser += 6 * size;
        }
        i++;
    }
}

void fill(Picture& img, int start_x, int start_y, unsigned char new_r, unsigned char new_g, unsigned char new_b) {
    if (start_x < 0 || start_x >= img.W || start_y < 0 || start_y >= img.H) {
        return;
    }

    unsigned char old_r = img.pic[start_y][start_x][0];
    unsigned char old_g = img.pic[start_y][start_x][1];
    unsigned char old_b = img.pic[start_y][start_x][2];

    if (old_r == new_r && old_g == new_g && old_b == new_b) {
        return;
    }

    int top = 0;
    ff_x[top] = start_x;
    ff_y[top] = start_y;
    top++;

    img.pic[start_y][start_x][0] = new_r;
    img.pic[start_y][start_x][1] = new_g;
    img.pic[start_y][start_x][2] = new_b;

    while (top > 0) {
        top--;
        int x = ff_x[top];
        int y = ff_y[top];

        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};

        int i = 0;
        while (i < 4) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < img.W && ny >= 0 && ny < img.H) {
                if (img.pic[ny][nx][0] == old_r && img.pic[ny][nx][1] == old_g && img.pic[ny][nx][2] == old_b) {
                    img.pic[ny][nx][0] = new_r;
                    img.pic[ny][nx][1] = new_g;
                    img.pic[ny][nx][2] = new_b;

                    if (top < MAX_PIX) {
                        ff_x[top] = nx;
                        ff_y[top] = ny;
                        top++;
                    }
                }
            }
            i++;
        }
    }
}

bool load_bmp(const char* filename, Picture& img) {
    ifstream ip(filename, ios::in | ios::binary);
    if (!ip) {
        cout << "Error opening " << filename << endl;
        return false;
    }
    unsigned char header[54];
    ip.read((char*)header, 54);
    if (header[0] != 'B' || header[1] != 'M') {
        cout << "Not a valid BMP file: " << endl;
        return false;
    }
    int w = header[21] * 16777216u + header[20] * 65536u + header[19] * 256u + header[18];
    int h = header[25] * 16777216u + header[24] * 65536u + header[23] * 256u + header[22];

    if (w <= 0 || h <= 0 || w > 1000 || h > 1000) {
        cout << "Image dimensions exceed maximum size of 1000x1000." << endl;
        return false;
    }

    img.W = w;
    img.H = h;
    int row = w * 3;
    int padding;
    if (row % 4 == 0) {
        padding = 0;
    } else {
        padding = 4 - (row % 4);
    }

    int r = h - 1;
    while (r >= 0) {
        int c = 0;
        while (c < w) {
            char bgr[3];
            ip.read(bgr, 3);
            img.pic[r][c][0] = bgr[2];
            img.pic[r][c][1] = bgr[1];
            img.pic[r][c][2] = bgr[0];
            c++;
        }
        int p = padding;
        while (p > 0) {
            char pad;
            ip.read(&pad, 1);
            p--;
        }
        r--;
    }
    cout << "Image loaded from " << filename << endl;
    return true;
}
bool save_bmp(const char* filename, Picture& img) {
    ofstream op(filename, ios::out | ios::binary);
    if (!op) {
        cout << "Error opening " << filename << endl;
        return false;
    }

    unsigned char header[54] = { 0 };
    header[0] = 'B';
    header[1] = 'M';
    int row = img.W * 3;
    int padding;
    if (row % 4 == 0) {
        padding = 0;
    } else {
        padding = 4 - (row % 4);
    }
    int filesize = 54 + (row + padding) * img.H;
    header[2] = filesize & 0xFF;
    header[3] = (filesize >> 8) & 0xFF;
    header[4] = (filesize >> 16) & 0xFF;
    header[5] = (filesize >> 24) & 0xFF;
    header[10] = 54;
    header[14] = 40;
    header[18] = img.W & 0xFF;
    header[19] = (img.W >> 8) & 0xFF;
    header[20] = (img.W >> 16) & 0xFF;
    header[21] = (img.W >> 24) & 0xFF;
    header[22] = img.H & 0xFF;
    header[23] = (img.H >> 8) & 0xFF;
    header[24] = (img.H >> 16) & 0xFF;
    header[25] = (img.H >> 24) & 0xFF;
    header[26] = 1;
    header[28] = 24;

    op.write((char*)header, 54);

    int r = img.H - 1;
    while (r >= 0) {
        int c = 0;
        while (c < img.W) {
            unsigned char bgr[3];
            bgr[2] = img.pic[r][c][0];
            bgr[1] = img.pic[r][c][1];
            bgr[0] = img.pic[r][c][2];
            op.write((char*)bgr, 3);
            c++;
        }
        int p = padding;
        while (p > 0) { 
            unsigned char pad = 0;
            op.write((char*)&pad, 1);
            p--;
        }
        r--;
    }
    op.close();
    cout << "Image saved to " << filename << endl;
    return true;
}