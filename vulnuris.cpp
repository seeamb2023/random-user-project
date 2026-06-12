#include <iostream>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>

using namespace std;

string exec(const char* cmd) 
{
    char buffer[128];
    string result = "";

    FILE* pipe = popen(cmd, "r");
    if (!pipe) throw runtime_error("popen() failed!");

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) 
    {
        result += buffer;
    }

    pclose(pipe);
    return result;
}

string extract(string data, string key) 
{
    size_t pos = data.find(key);
    if (pos == string::npos) return "Not found";

    size_t start = data.find(":", pos) + 2;
    size_t end = data.find("\"", start);
    return data.substr(start, end - start);
}

int main() 
{
    try 
    {
        string response = exec("curl -s https://randomuser.me/api/");

        string first = extract(response, "\"first\"");
        string last = extract(response, "\"last\"");
        string gender = extract(response, "\"gender\"");
        string email = extract(response, "\"email\"");
        string country = extract(response, "\"country\"");

        cout << "\nRandom User Details:\n";
        cout << "---\n";
        cout << "Name: " << first << " " << last << endl;
        cout <<"Gender: " <<gender<<endl;
        cout << "Email: " << email << endl;
        cout << "Country: " << country << endl;

    } 
    catch (exception& e) 
    {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}