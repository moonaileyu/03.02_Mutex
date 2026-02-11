#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>

using namespace std;

class FileWriter
{
private:
    string filename;
    mutex m;

public:
    FileWriter(const string& name)
    {
        filename = name;
    }

    void appendLine(const string& text)
    {
        lock_guard<mutex> lock(m);
        ofstream file(filename, ios::app);
        file << text << endl;
    }

    void appendLineUnsafe(const string& text)
    {
        ofstream file(filename, ios::app);
        file << text << endl;
    }
};

void writerTask(FileWriter& writer, int id)
{
    for (int i = 0; i < 5; i++)
    {
        writer.appendLine("Thread " + to_string(id) + " line " + to_string(i));
    }
}

void readFile(const string& filename)
{
    ifstream file(filename);
    string line;

    cout << endl;
    cout << "File content:" << endl;

    while (getline(file, line))
    {
        cout << line << endl;
    }
}

int main()
{
    FileWriter writer("output2.txt");

    ofstream("output2.txt", ios::trunc);

    vector<thread> threads;

    for (int i = 0; i < 3; i++)
    {
        threads.push_back(thread(writerTask, ref(writer), i + 1));
    }

    for (thread& t : threads)
    {
        t.join();
    }

    cout << endl;
    cout << "Done" << endl;

    thread reader(readFile, "output2.txt");
    reader.join();

    return 0;
}