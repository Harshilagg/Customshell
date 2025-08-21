#include <iostream>
#include <sstream>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    std::string input;
    while (true) {
        std::cout << "mysh> ";
        std::getline(std::cin, input);

        if (input.empty()) continue;
        if (input == "exit") break;

        // Split input into tokens
        std::istringstream iss(input);
        std::vector<char*> args;
        std::string token;
        while (iss >> token) {
            args.push_back(strdup(token.c_str())); // copy string to C-style
        }
        args.push_back(nullptr); // execvp expects null-terminated array

        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            if (execvp(args[0], args.data()) == -1) {
                perror("execvp failed");
            }
            exit(1);
        } else if (pid > 0) {
            // Parent process waits
            int status;
            waitpid(pid, &status, 0);
        } else {
            perror("fork failed");
        }

        for (auto arg : args) free(arg); // cleanup
    }
    return 0;
}
