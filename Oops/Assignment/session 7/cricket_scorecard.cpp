#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

class Match {
public:
    std::string team_a;
    std::string team_b;
    int runs_a;
    int runs_b;
};

const std::string FILE_NAME = "matches.txt";
const int MAX_MATCHES = 20;

// Writes the starting matches. A plain ofstream erases any old contents.
void write_matches()
{
    const Match matches[] = {
        {"Lions", "Sharks", 182, 175},
        {"Comets", "Meteors", 134, 148},
        {"Herons", "Otters", 150, 150},
        {"Pandas", "Yaks", 201, 198},
        {"Sharks", "Comets", 127, 119},
        {"Otters", "Lions", 173, 188}
    };

    std::ofstream file(FILE_NAME);
    if (!file.is_open()) {
        std::cout << "Could not open " << FILE_NAME << '\n';
        return;
    }
    for (const Match& m : matches)
        file << m.team_a << ' ' << m.runs_a << ' '
             << m.team_b << ' ' << m.runs_b << '\n';
    std::cout << "Starting matches written.\n";
}

// Returns the number of matches read, or -1 if there is no file
int load_matches(Match list[])
{
    std::ifstream file(FILE_NAME);
    if (!file)
        return -1;

    int count = 0;
    std::string a, b;
    int ra, rb;
    while (count < MAX_MATCHES && file >> a >> ra >> b >> rb) {
        list[count] = {a, b, ra, rb};
        count++;
    }
    return count;
}

void show_scorecard()
{
    Match list[MAX_MATCHES];
    int count = load_matches(list);
    if (count <= 0) {
        std::cout << "No matches saved yet\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        const Match& m = list[i];
        if (m.runs_a > m.runs_b)
            std::cout << m.team_a << ' ' << m.runs_a << " beat "
                      << m.team_b << ' ' << m.runs_b << '\n';
        else if (m.runs_b > m.runs_a)
            std::cout << m.team_b << ' ' << m.runs_b << " beat "
                      << m.team_a << ' ' << m.runs_a << '\n';
        else
            std::cout << m.team_a << ' ' << m.runs_a << " tied "
                      << m.team_b << ' ' << m.runs_b << '\n';
    }
    std::cout << "Matches: " << count << '\n';
}

// Asks until a single word is typed. Returns false if input ends.
bool read_team(const std::string& prompt, std::string& name)
{
    std::string line, extra;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::istringstream in(line);
        if (in >> name && !(in >> extra))
            return true;
        std::cout << "Enter one word.\n";
    }
    return false;
}

// Asks until a whole number of 0 or more is typed
bool read_runs(const std::string& prompt, int& runs)
{
    std::string line, extra;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::istringstream in(line);
        if (in >> runs && runs >= 0 && !(in >> extra))
            return true;
        std::cout << "Enter a number, 0 or more.\n";
    }
    return false;
}

void add_match()
{
    Match list[MAX_MATCHES];
    if (load_matches(list) == MAX_MATCHES) {
        std::cout << "Scorecard is full.\n";
        return;
    }

    Match m;
    if (!read_team("First team: ", m.team_a) || !read_runs("Its runs: ", m.runs_a) ||
        !read_team("Second team: ", m.team_b) || !read_runs("Its runs: ", m.runs_b))
        return;

    std::ofstream file(FILE_NAME, std::ios::app);   // add to the end
    if (!file.is_open()) {
        std::cout << "Could not open " << FILE_NAME << '\n';
        return;
    }
    file << m.team_a << ' ' << m.runs_a << ' '
         << m.team_b << ' ' << m.runs_b << '\n';
    std::cout << "Match saved.\n";
}

void show_highest()
{
    Match list[MAX_MATCHES];
    int count = load_matches(list);
    if (count <= 0) {
        std::cout << "No matches saved yet\n";
        return;
    }

    std::string team;
    int best = -1;
    for (int i = 0; i < count; i++) {
        if (list[i].runs_a > best) {
            best = list[i].runs_a;
            team = list[i].team_a;
        }
        if (list[i].runs_b > best) {
            best = list[i].runs_b;
            team = list[i].team_b;
        }
    }
    std::cout << "Highest innings: " << team << ' ' << best << '\n';
}

// Run with the word "seed" to write the starting matches
int main(int argc, char* argv[])
{
    if (argc > 1 && std::string(argv[1]) == "seed") {
        write_matches();
        return 0;
    }

    std::string choice;
    while (true) {
        std::cout << "\n1 Show scorecard  2 Add match  3 Highest score  4 Exit\nChoice: ";
        if (!std::getline(std::cin, choice) || choice == "4")
            break;

        if (choice == "1")
            show_scorecard();
        else if (choice == "2")
            add_match();
        else if (choice == "3")
            show_highest();
        else
            std::cout << "Invalid choice.\n";
    }
    return 0;
}
