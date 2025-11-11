#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>  
using namespace std;

struct OmniHeader {
    uint32_t magic;
    uint64_t total_size;
    uint32_t block_size;
    char label[32];
};

int main() {
    string filename;

    cout << "Enter .omni file name to open: ";
    cin >> filename;

    ifstream fs(filename, ios::binary);

    if (!fs) {
        cerr << "Error opening file\n";
        return 1;
    }

    OmniHeader header;
    fs.read(reinterpret_cast<char*>(&header), sizeof(header));

    if (header.magic != 0x4F4D4E49) {
        cerr << "Error: Invalid file format (wrong magic number)\n";
        return 1;
    }

    cout << "\nFile system loaded successfully!" << endl;
    cout << "Label       : " << header.label << endl;
    cout << "Total Size  : " << header.total_size << " bytes" << endl;
    cout << "Block Size  : " << header.block_size << " bytes" << endl;

    fs.close();
    return 0;
}
