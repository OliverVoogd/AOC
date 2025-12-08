#include <iostream>

#include "../Scanner.h"
#include "../utility.h"

using namespace std;

Scanner *scanner;

int rotationsToZero(int dialPosition = 50)
{
    cout << "The dial starts by pointing at " << dialPosition << endl;
    int numRotationsToZero = 0;
    while (!scanner->finished())
    {
        int sign = scanner->scanChar() == 'L' ? -1 : 1;
        dialPosition += (sign * scanner->scanUInt());
        dialPosition = clamp(dialPosition, 0, 99);
        // cout << "the dial is rotated " << sign << " to point at " << dialPosition << endl;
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