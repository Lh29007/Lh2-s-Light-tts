#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {
void print_help(const char* program) {
    std::cout
        << "Light TTS 0.1.0\n"
        << "Usage: " << program << " [options] TEXT\n\n"
        << "Options:\n"
        << "  --voice VOICE    eSpeak NG voice (default: en)\n"
        << "  --output FILE    WAV output (default: speech.wav)\n"
        << "  --speed WPM      Speaking speed, 80..450 (default: 165)\n"
        << "  --pitch VALUE    Pitch, 0..99 (default: 50)\n"
        << "  -h, --help       Show this help\n\n"
        << "Requires eSpeak NG installed on the device.\n";
}

bool parse_range(const std::string& value, int minimum, int maximum) {
    if (value.empty()) return false;
    char* end = nullptr;
    errno = 0;
    const long number = std::strtol(value.c_str(), &end, 10);
    return errno == 0 && end != value.c_str() && *end == '\0' &&
           number >= minimum && number <= maximum;
}

int launch_espeak(const std::vector<std::string>& arguments) {
    std::vector<char*> argv;
    argv.reserve(arguments.size() + 1);
    for (const auto& item : arguments) {
        argv.push_back(const_cast<char*>(item.c_str()));
    }
    argv.push_back(nullptr);

    const pid_t child = fork();
    if (child < 0) {
        std::cerr << "light-tts: fork failed: " << std::strerror(errno) << "\n";
        return 1;
    }

    if (child == 0) {
        execvp(argv[0], argv.data());
        std::cerr << "light-tts: cannot launch espeak-ng. Install it with: pkg install espeak-ng\n";
        _exit(errno == ENOENT ? 127 : 126);
    }

    int status = 0;
    while (waitpid(child, &status, 0) < 0) {
        if (errno == EINTR) continue;
        std::cerr << "light-tts: waitpid failed: " << std::strerror(errno) << "\n";
        return 1;
    }

    if (WIFEXITED(status)) return WEXITSTATUS(status);
    std::cerr << "light-tts: eSpeak NG did not finish normally\n";
    return 1;
}
} // namespace

int main(int argc, char** argv) {
    std::string voice = "en";
    std::string output = "speech.wav";
    std::string speed = "165";
    std::string pitch = "50";
    std::vector<std::string> words;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            print_help(argv[0]);
            return 0;
        }

        if (arg == "--voice" || arg == "--output" ||
            arg == "--speed" || arg == "--pitch") {
            if (i + 1 >= argc) {
                std::cerr << "light-tts: missing value after " << arg << "\n";
                return 2;
            }
            const std::string value = argv[++i];

            if (arg == "--voice") {
                voice = value;
            } else if (arg == "--output") {
                output = value;
            } else if (arg == "--speed") {
                if (!parse_range(value, 80, 450)) {
                    std::cerr << "light-tts: speed must be between 80 and 450\n";
                    return 2;
                }
                speed = value;
            } else {
                if (!parse_range(value, 0, 99)) {
                    std::cerr << "light-tts: pitch must be between 0 and 99\n";
                    return 2;
                }
                pitch = value;
            }
            continue;
        }

        if (!arg.empty() && arg[0] == '-') {
            std::cerr << "light-tts: unknown option " << arg << "\n";
            return 2;
        }
        words.push_back(arg);
    }

    if (words.empty()) {
        std::cerr << "light-tts: no text provided. Use --help.\n";
        return 2;
    }

    std::string text;
    for (const auto& word : words) {
        if (!text.empty()) text += " ";
        text += word;
    }

    return launch_espeak({"espeak-ng", "-v", voice, "-s", speed,
                          "-p", pitch, "-w", output, text});
}
