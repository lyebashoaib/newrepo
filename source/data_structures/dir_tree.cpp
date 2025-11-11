#include <iostream>
#include <vector>
#include <string>

using namespace std;

class FileEntry 
{
public:
    string name;
    FileEntry(string n) : name(n) {}
};

class DirectoryNode 
{
public:
    string name;
    DirectoryNode *parent;
    vector<DirectoryNode*> subdirs;
    vector<FileEntry*> files;

    DirectoryNode(string n) : name(n), parent(nullptr) {}

    void addSubdirectory(string dirName)
     {
        DirectoryNode* dir = new DirectoryNode(dirName);
        dir->parent = this;
        subdirs.push_back(dir);
    }

    void addFile(string fileName)
    {
        FileEntry* file = new FileEntry(fileName);
        files.push_back(file);
    }

    void printTree(int level = 0) 
    {
        for (int i = 0; i < level; i++)
        {
             cout << "  ";
        }
        cout  << name << endl;

        for (auto file : files)
        {
            for (int i = 0; i <= level; i++) 
            { 
                cout << "  ";
            }
            cout << file->name << endl;
        }

        for (auto dir : subdirs) 
        {
            dir->printTree(level + 1);
        }
    }
};

int main() 
{
    DirectoryNode root("root");

    root.addSubdirectory("home");
    root.addSubdirectory("logs");

    DirectoryNode* home = root.subdirs[0];
    home->addSubdirectory("user");

    DirectoryNode* user = home->subdirs[0];
    user->addFile("file1.txt");
    user->addFile("notes.docx");

    root.printTree();

    return 0;
}
