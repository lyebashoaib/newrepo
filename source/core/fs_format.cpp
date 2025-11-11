#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint> 

using namespace std;

struct OmniHeader 
{
    uint32_t magic;
    uint64_t total_size;
    uint32_t block_size;
    char label[32];
};

int main() 
{
    string filename;
    uint64_t total_size, block_size;

    cout << "Enter name of .omni file to create: ";
    cin >> filename;

    cout << "Enter total file system size (in bytes): ";
    cin >> total_size;

    cout << "Enter block size (in bytes): ";
    cin >> block_size;

    ofstream fs(filename, ios::binary);

    if (!fs)
    {
        cerr << "Error creating file\n";
        return 1;
    }

    OmniHeader header;
    header.magic = 0x4F4D4E49;
    header.total_size = total_size;
    header.block_size = block_size;
    strcpy(header.label, "FileVerseFS");

    fs.write(reinterpret_cast<char*>(&header), sizeof(header));
    fs.seekp(total_size - 1, ios::beg);
    fs.put(0);

    fs.close();

    cout << "File system image '" << filename << "' created successfully!" << endl;
    cout << "Total size: " << total_size << " bytes | Block size: " << block_size << " bytes" << endl;

    return 0;
}
