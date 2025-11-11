#include <iostream>
#include <vector>

using namespace std;

class Bitmap 
{
private:
    vector<bool> map;  
public:
    
    Bitmap(int size) : map(size, false) {}  

    void set(int index) 
    {

        if (index < map.size()) 
        {
            map[index] = true;
        }
    }
    void clear(int index) 
    {
        if (index < map.size()) 
        {
            map[index] = false;
        }
    }
    bool test(int index) 
    {

        if (index < map.size()) 
        {
            return map[index];
        }
        return false;
    }

    int findFree()
    {
        for (int i = 0; i < map.size(); ++i) 
        {
            if (!map[i])
            {
                 return i;  
            }
        }
        return -1;  
    }
};

int main() 
{
    Bitmap bitmap(10);  
    bitmap.set(3);  
    bitmap.set(5);  

    cout << "Block 3 used? " << (bitmap.test(3) ? "Yes" : "No") << endl;
    cout << "First free block: " << bitmap.findFree() << endl;

    bitmap.clear(3);
    cout << "Block 3 used? " << (bitmap.test(3) ? "Yes" : "No") << endl;

    return 0;
}
