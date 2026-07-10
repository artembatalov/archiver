#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
#include "argparser.h"

namespace nargparse {

    int GetArgumentRepeatedSize(Argument& argument) {
        if (argument.data_type == kInteger) {
            return argument.repeated_int.size();
        }
        if (argument.data_type == kFloat) {
            return argument.repeated_float.size();
        }
        return argument.repeated_str.size();
    }

    std::string ExtractValue(std::string str) {
        std::string res = "";
        bool is_equal_sign = false;
        for (int i = 0; i < str.size(); i++) {
            if (is_equal_sign) {
                res = res + str[i];
            }
            if (str[i] == '=') {
                is_equal_sign = true;
            }
        }
        return res;
    }
    
    void ArgumentParser::AddFlag(
        const std::string& name_short, 
        const std::string& name_full, 
        bool* target,
        const std::string& name,
        bool default_value) {

        Flag new_flag = {};
        new_flag.name_short = name_short;
        new_flag.name_full = name_full;
        new_flag.target = target;
        new_flag.name = name;
        flags_.push_back(new_flag);

        *target = default_value;
    }

    void ArgumentParser::AddArgument(
        int* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const int&), 
        std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_int = func;
        new_argument.description = description;
        new_argument.data_type = kInteger;
        new_argument.is_named = false;
        arguments_.push_back(new_argument);
    }

    void ArgumentParser::AddArgument( 
        const std::string& name_short, 
        const std::string& name_full,
        int* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const int&),
        const std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.name_full = name_full;
        new_argument.name_short = name_short;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_int = func;
        new_argument.description = description;
        new_argument.data_type = kInteger;
        new_argument.is_named = true;
        arguments_.push_back(new_argument);
    }

    void ArgumentParser::AddArgument(
        float* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const float&), 
        const std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_float = func;
        new_argument.description = description;
        new_argument.data_type = kFloat;
        new_argument.is_named = false;
        arguments_.push_back(new_argument);
    }

    void ArgumentParser::AddArgument( 
        const std::string& name_short, 
        const std::string& name_full,
        float* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const float&),
        const std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.name_full = name_full;
        new_argument.name_short = name_short;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_float = func;
        new_argument.description = description;
        new_argument.data_type = kFloat;
        new_argument.is_named = true;
        arguments_.push_back(new_argument);
    }

    void ArgumentParser::AddArgument(
        std::string* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const std::string&), 
        const std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_str = func;
        new_argument.description = description;
        new_argument.data_type = kString;
        new_argument.is_named = false;
        arguments_.push_back(new_argument);
    }

    void ArgumentParser::AddArgument( 
        const std::string& name_short, 
        const std::string& name_full,
        std::string* target,
        const std::string& name,
        NargsType nargs_type,
        bool (*func)(const std::string&),
        const std::string description) {
        
        Argument new_argument = {};
        new_argument.target = target;
        new_argument.name = name;
        new_argument.name_full = name_full;
        new_argument.name_short = name_short;
        new_argument.nargs_type = nargs_type;
        new_argument.valid_str = func;
        new_argument.description = description;
        new_argument.data_type = kString;
        new_argument.is_named = true;
        arguments_.push_back(new_argument);
    }

    bool ArgumentParser::IsFlagProcessed(std::string argvi) {
        for (int i = 0; i < flags_.size(); i++) {
            if (argvi == flags_[i].name_short
                || argvi == flags_[i].name_full) {
                *((bool*)flags_[i].target) = true;
                return true;
            }
        }
        return false;
    }

    bool ArgumentParser::IsCorrectInteger(std::string argvi) {
        for (int i = 0; i < argvi.size(); i++) {
            if (argvi[0] == '-' && argvi[1] != '\0') {
                continue;
            }
            if (argvi[i] > '9' || argvi[i] < '0') {
                return false;
            }
            if (i > 11) {
                return false;
            }
        }
        return argvi.size() > 0;
    }

    bool ArgumentParser::IsCorrectFloat(std::string argvi) {
        int points = 0;
        for (int i = 0; i < argvi.size(); i++) {
            if (argvi[0] == '-' && argvi[1] != '\0') {
                continue;
            }
            if (argvi[i] == '.') {
                points += 1;
                continue;
            }
            if (argvi[i] > '9' || argvi[i] < '0') {
                return false;
            }
        }
        return (points <= 1) && argvi.size() > 0;
    }

    bool ArgumentParser::IsCorrectString(std::string argvi) {
        return argvi.size() < max_argument_len;
    }

    bool IsValidInteger(Argument& argument, std::string argvi) {
        if (argument.valid_int != nullptr) {
            return argument.valid_int(std::stoi(argvi));
        }
        return true;
    }

    bool IsValidFloat(Argument& argument, std::string argvi) {
        if (argument.valid_float != nullptr) {
            return argument.valid_float(std::stof(argvi));
        }
        return true;
    }

    bool IsValidString(Argument& argument, std::string argvi) {
        if (argument.valid_str != nullptr) {
            return argument.valid_str(argvi);
        }
        return true;
    }

    void ArgumentParser::ProcessIntegerElement(
        Argument& argument,
        std::string argvi) {
        int add = std::stoi(argvi);
        argument.repeated_int.push_back(add);
        if (argument.repeated_int.size() == 1) {
            *((int*)argument.target) = add;
            return;
        }
    }

    void ArgumentParser::ProcessFloatElement(
        Argument& argument,
        std::string argvi) {
        float add = std::stof(argvi);
        argument.repeated_float.push_back(add);
        if (argument.repeated_float.size() == 1) {
            *((float*)argument.target) = add;
            return;
        }
    }

    void ArgumentParser::ProcessStringElement(
        Argument& argument,
        std::string argvi) {
        argument.repeated_str.push_back(argvi);
        if (argument.repeated_str.size() == 1) {
            *((std::string*)argument.target) = argvi;
        }
    }

    bool ArgumentParser::ProcessElement(
        Argument& argument,
        std::string argvi) {
        if (argument.nargs_type == kNargsRequired
            && (argument.data_type == kInteger 
                && argument.repeated_int.size() > 1
            ||  argument.data_type == kFloat 
                && argument.repeated_float.size() > 1
            ||  argument.data_type == kString 
                && argument.repeated_str.size() > 1)) {
            return false;
        }
        if (argument.data_type == kInteger 
            && IsCorrectInteger(argvi)
            && IsValidInteger(argument, argvi)) {
            ProcessIntegerElement(argument, argvi);
            return true;
        }
        if (argument.data_type == kFloat
            && IsCorrectFloat(argvi)
            && IsValidFloat(argument, argvi)) {
            ProcessFloatElement(argument, argvi);
            return true;
        }
        if (argument.data_type == kString
            && IsCorrectString(argvi)
            && IsValidString(argument, argvi)) {
            ProcessStringElement(argument, argvi);
            return true;
        }
        return false;
    }

    bool ArgumentParser::IsNotEqualSignsSyntaxProcessed(
        std::vector<std::string> &inp,
        int argc, 
        int& i) {
        for (int j = 0; j < arguments_.size(); j++) {
            if (inp[i] == arguments_[j].name_short
            || inp[i] == arguments_[j].name_full) {
                if (i + 1 >= argc) {
                    return false;
                }
                else {
                    i += 1;
                    return ProcessElement(arguments_[j], inp[i]);
                }
            }
        }
        return false;
    }

    bool EqualSignUsedOnce(std::string argvi) {
        int count = 0;
        for (int i = 0; i < argvi.size(); i++) {
            if (argvi[i] == '=') {
                count += 1;
            }
        }
        return count == 1;
    }

    std::string ExtractName(std::string argvi) {
        std::string res = "";
        for (int i = 0; i < argvi.size(); i++) {
            if (argvi[i] == '=') {
                return res;
            }
            res = res + argvi[i];
        }
        return res;
    }

    bool ArgumentParser::IsEqualSignsSyntaxProcessed(
        std::vector<std::string> &inp, 
        int argc, 
        int& i) {
        if (!EqualSignUsedOnce(inp[i])) {
            return false;
        }
        for (int j = 0; j < arguments_.size(); j++) {
            if (ExtractName(inp[i]) == arguments_[j].name_full) {
                return ProcessElement(arguments_[j], 
                    ExtractValue(inp[i]));
            }
        }
        return false;
    }

    bool ArgumentParser::IsNamedArgumentProcessed(
        std::vector<std::string> &inp,
        int argc, 
        int& i) {
        if (EqualSignUsedOnce(inp[i])) {
            return IsEqualSignsSyntaxProcessed(inp, argc, i);
        }
        return IsNotEqualSignsSyntaxProcessed(inp, argc, i);
    }

    bool ArgumentParser::IsPositionalArgumentProcessed(std::string argvi, 
                                                       int& pai) {
        int pai_counter = pai;
        for (int i = 0; i < arguments_.size(); i++) {
            if (!arguments_[i].is_named) {
                if (pai_counter == 0) {
                    bool processed = ProcessElement(arguments_[i], argvi);
                    if (processed) {
                        if (arguments_[i].nargs_type == kNargsRequired) {
                            pai += 1;
                        }
                        return true;
                    }
                    else {
                        return false;
                    }
                }
                else {
                    pai_counter -= 1;
                }
            }
        }
        return false;
    }

    bool ArgumentParser::CheckParsing() {
        for (int i = 0; i < arguments_.size(); i++) {
            if (arguments_[i].nargs_type == kNargsRequired
            && GetArgumentRepeatedSize(arguments_[i]) > 1) {
                return false;
            }
            if (arguments_[i].nargs_type == kNargsOneOrMore
            && GetArgumentRepeatedSize(arguments_[i]) < 1) {
                return false;
            }
        }
        return true;
    }

    bool ArgumentParser::Parse(int argc, const char** argv) {
        std::vector<std::string>inp(argc);
        for (int i = 0; i < argc; i++) {
            if (!IsCorrectString(argv[i])) {
                return false;
            }
            inp[i] = argv[i];
        }
        int pai = 0;
        for (int i = 1; i < argc; i++) {
            if (IsFlagProcessed(inp[i])) {
                continue;
            }
            if (IsNamedArgumentProcessed(inp, argc, i)) {
                continue;
            }
            if (IsPositionalArgumentProcessed(inp[i], pai)) {
                continue;
            }
            return false;
        }
        return CheckParsing();
    }

    bool ArgumentParser::GetRepeated(std::string name, 
                                     int i, 
                                     std::string* value) {
        for (int j = 0; j < arguments_.size(); j++) {
            if (arguments_[j].data_type == kString
            && arguments_[j].name == name
            && i < arguments_[j].repeated_str.size()) {
                *value = arguments_[j].repeated_str[i];
                return true;
            }
        }
        return false;
    }

    bool ArgumentParser::GetRepeated(std::string name, int i, float* value) {
        for (int j = 0; j < arguments_.size(); j++) {
            if (arguments_[j].data_type == kFloat
            && arguments_[j].name == name
            && i < arguments_[j].repeated_float.size()) {
                *value = arguments_[j].repeated_float[i];
                return true;
            }
        }
        return false;
    }

    bool ArgumentParser::GetRepeated(std::string name, int i, int* value) {
        for (int j = 0; j < arguments_.size(); j++) {
            if (arguments_[j].data_type == kInteger
            && arguments_[j].name == name
            && i < arguments_[j].repeated_int.size()) {
                *value = arguments_[j].repeated_int[i];
                return true;
            }
        }
        return false;
    }

    int ArgumentParser::GetRepeatedCount(std::string name) {
        for (int i = 0; i < arguments_.size(); i++) {
            if (arguments_[i].data_type == kInteger
            && arguments_[i].name == name) {
                return arguments_[i].repeated_int.size();
            }
            if (arguments_[i].data_type == kFloat
            && arguments_[i].name == name) {
                return arguments_[i].repeated_float.size();
            }
            if (arguments_[i].data_type == kString
            && arguments_[i].name == name) {
                return arguments_[i].repeated_str.size();
            }
        }
        return 0;
    }
}  // namespace nargparse