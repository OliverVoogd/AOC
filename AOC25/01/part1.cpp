#include <iostream>

#include "../Scanner.h"

using namespace std;

Scanner *scanner;

#define DEBUGPRINT

int wrap(int val, const int &bottom, const int &top)
{
    int dist = top - bottom;
    if (val >= bottom && val < top)
        return val;
    while (val >= top)
    {
        val = val - dist;
    }
    while (val < bottom)
    {
        val = val + dist;
    }

    return val;
}

int rotationsToZero(int dialPosition = 50)
{
#ifdef DEBUGPRINT
    cout << "The dial starts by pointing at " << dialPosition << endl;
#endif
    int numRotationsToZero = 0;
    while (!scanner->finished())
    {
        char csign = scanner->scanChar();
        uint val = scanner->scanUInt();
#ifdef DEBUGPRINT
        cout << csign << val << "<> ";
#endif

        int sign = csign == 'L' ? -1 : 1;
        dialPosition += (sign * val);
        dialPosition = wrap(dialPosition, 0, 100);
#ifdef DEBUGPRINT
        cout << "the dial is rotated " << sign << " by " << val << " to point at " << dialPosition << endl;
#endif
        if (dialPosition == 0)
            numRotationsToZero++;
    }
    return numRotationsToZero;
}

int main()
{
    scanner = new Scanner("input.txt", true);

    // cout << clamp(-18, 0, 99);

    cout << "Rotations to Zero = " << rotationsToZero() << endl;

    delete scanner;
}