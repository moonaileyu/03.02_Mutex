#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>

using namespace std;

mutex m;

void writeFile(int id)
{
    for (int i = 0; i < 5; i++)
    {
        lock_guard<mutex> lock(m);
        ofstream file("output.txt", ios::app);

        file << "Thread " << id << " line " << i << endl;
    }
}

void readFile()
{
    ifstream file("output.txt");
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
    vector<thread> threads;

    ofstream("output.txt", ios::trunc);

    for (int i = 0; i < 3; i++)
    {
        threads.push_back(thread(writeFile, i + 1));
    }

    for (thread& t : threads)
    {
        t.join();
    }

    readFile();

    return 0;
}