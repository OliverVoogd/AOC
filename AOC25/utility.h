
int clamp(const int &val, const int &bottom, const int &top)
{
    if (val < bottom)
        return (top + 1) + val;
    if (val >= top)
        return val - (top + 1);
    return val;
}