#ifndef ARGPARSER_H
#define ARGPARSER_H
#include <cstddef>
#include <string>
#include <vector>

namespace nargparse {

    enum ArgumentType {
        kInteger,
        kFloat,
        kString
    };

    enum NargsType {
        kNargsRequired,
        kNargsOptional,
        kNargsZeroOrMore,
        kNargsOneOrMore
    };

    struct Argument {
        ArgumentType data_type;
        NargsType nargs_type;
        std::string name_full;
        std::string name_short;
        std::string name;
        void* target = nullptr;

        bool (*valid_int)(const int&) = nullptr;
        bool (*valid_float)(const float&) = nullptr;
        bool (*valid_str)(const std::string&) = nullptr;

        std::vector<int> repeated_int;
        std::vector<float> repeated_float;
        std::vector<std::string> repeated_str;

        
        std::string description;

        bool is_named = false;
    };

    struct Flag {
        std::string name_full;
        std::string name_short;
        std::string name;
        void* target = nullptr;
    };

    class ArgumentParser {
    public:

        void AddFlag(
            const std::string& name_short, 
            const std::string& name_full, 
            bool* target,
            const std::string& name,
            bool default_value = false
        );

        void AddArgument(
            int* target,
            const std::string& name,
            NargsType nargs_type = kNargsRequired,
            bool (*func)(const int&) = nullptr, 
            const std::string description = ""
        );

        void AddArgument( 
            const std::string& name_short, 
            const std::string& name_full,
            int* target,
            const std::string& name,
            NargsType nargss_type = kNargsRequired,
            bool (*func)(const int&) = nullptr,
            const std::string description = ""
        );

        void AddArgument(
            float* target,
            const std::string& name,
            NargsType nargs_type = kNargsRequired,
            bool (*func)(const float&) = nullptr, 
            const std::string description = ""
        );

        void AddArgument( 
            const std::string& name_short, 
            const std::string& name_full,
            float* target,
            const std::string& name,
            NargsType nargs_type = kNargsRequired,
            bool (*func)(const float&) = nullptr,
            const std::string description = ""
        );

        void AddArgument(
            std::string* target,
            const std::string& name,
            NargsType nargs_type = kNargsRequired,
            bool (*func)(const std::string&) = nullptr, 
            const std::string description = ""
        );

        void AddArgument( 
            const std::string& name_short, 
            const std::string& name_full,
            std::string* target,
            const std::string& name,
            NargsType nargs_type = kNargsRequired,
            bool (*func)(const std::string&) = nullptr,
            const std::string description = ""
        );

        bool Parse(int argc, const char** argv);

        int GetRepeatedCount(std::string name);

        bool GetRepeated(std::string name, int i, std::string* value);
        bool GetRepeated(std::string name, int i, float* value);
        bool GetRepeated(std::string name, int i, int* value);
        
        size_t max_argument_len = 128;

    private:
        bool IsFlagProcessed(std::string argvi);

        bool IsNamedArgumentProcessed(
            std::vector<std::string> &inp, 
            int argc, 
            int& i
        );

        bool IsEqualSignsSyntaxProcessed(
            std::vector<std::string> &inp, 
            int argc, 
            int& i
        );

        bool IsNotEqualSignsSyntaxProcessed(
            std::vector<std::string> &inp, 
            int argc, 
            int& i
        );

        bool IsPositionalArgumentProcessed(std::string argvi, int& pai);

        bool IsCorrectInteger(std::string argvi);
        bool IsCorrectFloat(std::string argvi);
        bool IsCorrectString(std::string argvi);

        void ProcessIntegerElement(Argument& argument, std::string argvi);
        void ProcessFloatElement(Argument& argument, std::string argvi);
        void ProcessStringElement(Argument& argument, std::string argvi);

        bool ProcessElement(Argument& argument, std::string argvi);
        bool CheckParsing();
        std::string name_;

        std::vector<Argument> arguments_;
        std::vector<Flag> flags_;

        bool help_enabled_ = false;
    };

}  // namespace nargparse
#endif