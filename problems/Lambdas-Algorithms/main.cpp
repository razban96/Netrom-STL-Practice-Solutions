#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

// Seteaza "" pentru input.txt, "1" pentru input1.txt, "2" pentru input2.txt etc.
#define TEST_ID "2"

#ifdef LOCAL
struct IoRedirector
{
    ifstream fin;
    ofstream fout;
    streambuf* orig_cin = nullptr;
    streambuf* orig_cout = nullptr;

    bool init(const string& in_path, const string& out_path)
    {
        fin.open(in_path);
        if (!fin.is_open())
        {
            cerr << "Eroare: nu s-a putut deschide fisierul de input: " << in_path << '\n';
            return false;
        }

        fout.open(out_path);
        if (!fout.is_open())
        {
            cerr << "Eroare: nu s-a putut deschide fisierul de output: " << out_path << '\n';
            return false;
        }

        orig_cin = cin.rdbuf(fin.rdbuf());
        orig_cout = cout.rdbuf(fout.rdbuf());
        return true;
    }

    ~IoRedirector()
    {
        if (orig_cin)
        {
            cin.rdbuf(orig_cin);
        }
        if (orig_cout)
        {
            cout.rdbuf(orig_cout);
        }
    }
};
#endif

// Implementeaza cerintele problemei folosind cin / cout

// helper function pentru a lua toate permisiunile unui user
uint8_t getUserPermission(unordered_map<string, unordered_set<string>>& rolesOfUsers,
                          unordered_map<string, unordered_map<string, uint8_t>>& permissionsOfRoles,
                          const string& user,
                          const string& permission)
{
    uint8_t totalMask = 0;
    for_each(rolesOfUsers[user].begin(),
             rolesOfUsers[user].end(),
             [&](const string& role) { totalMask |= permissionsOfRoles[role][permission]; });
    // adauga nivelurile de access ale permisiunilor userului

    // daca are deny
    if (totalMask & 1)
        totalMask = 0b0001;

    return totalMask;
}

// aduce in format string nivelurile de access
string bitsToString(const uint8_t mask)
{
    const string levels = "rwxd"; // model de access
    string res(4, '-'); // gol momentan
    int bit = 3; // pornim de la MSB

    transform(levels.begin(),
              levels.end(),
              res.begin(),
              [&](const char c) { return (mask & (1 << bit--)) ? c : '-'; });

    return res;
}

void solve()
{
    size_t numberOfUsers, numberOfRolesToPermissions, noOfIdentifiableUsersAccess;

    unordered_map<string, unordered_set<string>> rolesOfUsers;
    unordered_map<string, unordered_map<string, uint8_t>> permissionsOfRoles;
    unordered_set<string> permissions;

    // citim useri si rolurile fiecaruia
    cin >> numberOfUsers;
    for (size_t i = 0; i < numberOfUsers; ++i)
    {
        string user, role;
        cin >> user >> role;
        // append la roluri pentru useri
        rolesOfUsers[user].insert(role);
    }

    // pentru fiecare rol citim permisiunile si dam append la niveluri de acces
    cin >> numberOfRolesToPermissions;
    for (size_t i = 0; i < numberOfRolesToPermissions; ++i)
    {
        string role, permission, accessLevel;
        cin >> role >> permission >> accessLevel;

        // tinem minte toate permisiunile
        permissions.insert(permission);

        uint8_t& mask = permissionsOfRoles[role][permission];
        for_each(accessLevel.begin(),
                 accessLevel.end(),
                 [&mask](const char c)
                 {
                     // in functie de fiecare caracter din accessLevel
                     // face OR logic pe mask cu bitul respectiv
                     // acelui nivel de acces
                     if (c == 'r')
                         mask |= 0b1000;
                     else if (c == 'w')
                         mask |= 0b0100;
                     else if (c == 'x')
                         mask |= 0b0010;
                     else if (c == 'd')
                         mask |= 0b0001;
                 });
    }

    // vedem ce permisiuni are fiecare user cerut
    cin >> noOfIdentifiableUsersAccess;
    for (size_t i = 0; i < noOfIdentifiableUsersAccess; ++i)
    {
        string user, permission, permissionType;
        cin >> user >> permission;

        uint8_t totalMask = getUserPermission(rolesOfUsers, permissionsOfRoles, user, permission);
        permissionType = bitsToString(totalMask);

        cout << user << " " << permission << " " << permissionType << "\n";
    }

    // verificam userii care au toate permisiunile powerful
    // din toate rolurile pentru a fi admini
    for_each(rolesOfUsers.begin(),
             rolesOfUsers.end(),
             [&](const auto& check)
             {
                 const string& user = check.first;

                 bool isAdmin =
                     !permissions.empty() &&
                     all_of(permissions.begin(),
                            permissions.end(),
                            [&](const string& perm)
                            {
                                return getUserPermission(
                                           rolesOfUsers, permissionsOfRoles, user, perm) == 14;
                            });

                 if (isAdmin)
                     cout << user << " is admin\n";
             });
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

#ifdef LOCAL
    string input_path = string(IO_DIR) + "/input" + TEST_ID + ".txt";
    string output_path = string(IO_DIR) + "/my_output.txt";

    if (argc >= 3)
    {
        input_path = argv[1];
        output_path = argv[2];
    }

    IoRedirector io;
    if (!io.init(input_path, output_path))
    {
        return 1;
    }
#endif

    solve();

    return 0;
}
