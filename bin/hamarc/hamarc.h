#ifndef HAMARC_H
#define HAMARC_H
#include "argparser.h"

namespace hamarc {
    class HammingArchivier {
    public:
        HammingArchivier(int argc, char** argv)
            : argc_(argc)
            , argv_(argv)
        {
            InitParser();
        }

        bool Run();

    private:
        int argc_;
        char** argv_;
        nargparse::ArgumentParser parser_;
        bool parser_response_;


        std::string arch_name_;
        std::string file_;
        bool is_create_ = false;
        bool is_list_ = false;
        bool is_extract_ = false;
        bool is_append_ = false;
        bool is_delete_ = false;
        bool is_concatenate_ = false;

        void InitParser();

        bool CreateNewArchieve();
        bool ConcatenateArhchieves();
        bool DisplayFilesList();
        bool ExtractFiles();
        bool AppendFile();
        bool DeleteFile();

        bool CheckCommandsNumber();
        bool IsDelete(std::string& file_name);
    };
}  // namespace hamarc
#endif