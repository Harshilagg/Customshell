#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>   // fork, execvp
#include <sys/wait.h> // wait

// Function to split input line into tokens
std::vector<char*> parseInput(std::string input) {
    std::stringstream ss(input);
    std::string token;
    std::vector<char*> args;

    while (ss >> token) {
        char *arg = new char[token.size() + 1];
        std::copy(token.begin(), token.end(), arg);
        arg[token.size()] = '\0';
        args.push_back(arg);
    }
    args.push_back(nullptr); // execvp needs null-terminated array
    return args;
}

int main() {
    std::string input;

    while (true) {
        std::cout << "myshell> ";
        std::getline(std::cin, input);

        if (input == "exit") break;  // Exit command

        // Parse the input
        std::vector<char*> args = parseInput(input);
        if (args.size() == 1) continue; // Empty command

        pid_t pid = fork();
        if (pid == 0) {
            // Child process → execute command
            if (execvp(args[0], args.data()) == -1) {
                perror("myshell");
            }
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            // Parent process → wait for child
            int status;
            waitpid(pid, &status, 0);
        } else {
            perror("fork failed");
        }

        // Free allocated memory
        for (auto arg : args) {
            delete[] arg;
        }
    }

    return 0;
}
