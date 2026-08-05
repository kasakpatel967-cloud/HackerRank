#include <iostream>
#include <string>
#include <map>
#include <stack>
#include <sstream>

using namespace std;

int main()
{
    int n, q;
    cin >> n >> q;
    cin.ignore();

    map<string, string> mp;
    stack<string> tags;

    for (int i = 0; i < n; i++)
    {
        string line;
        getline(cin, line);

        // Closing tag
        if (line.substr(0, 2) == "</")
        {
            tags.pop();
        }
        else
        {
            // Remove '<' and '>'
            line = line.substr(1, line.length() - 2);

            stringstream ss(line);

            string tag;
            ss >> tag;

            // Build current tag path
            string currentPath;

            if (tags.empty())
                currentPath = tag;
            else
                currentPath = tags.top() + "." + tag;

            tags.push(currentPath);

            // Read attributes
            string attr, equal, value;

            while (ss >> attr)
            {
                ss >> equal;
                ss >> value;

                // Remove quotation marks
                value = value.substr(1, value.length() - 2);

                mp[currentPath + "~" + attr] = value;
            }
        }
    }

    // Process queries
    while (q--)
    {
        string query;
        getline(cin, query);

        if (mp.find(query) != mp.end())
            cout << mp[query] << endl;
        else
            cout << "Not Found!" << endl;
    }

    return 0;
}