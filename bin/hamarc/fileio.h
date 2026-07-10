#ifndef FILEIO_H
#define FILEIO_H
#include <vector>

namespace fileio {
    class File {
    public:
        File(std::string archieve_path_) 
            : archieve_path_(archieve_path_)
        {
            ExtractArchieveName();
            ExtractArchievePath();
        }

        bool CreateArchieve();
        bool WriteFileInArchieve(std::string& file_path);
        void WriteFromArchieve(std::string file_name, int i);

        int GetExistingArchieveFileNumber();
        std::string GetExistingArchieveFileName(int i);

        bool ExtractFileFromArchieve(std::string file_name);

        bool IsArchieveExist();
        void WriteMetadata();
        void DisplayFilesList();
        void ExtractFileNames();

    private:
        std::string archieve_name_ = "";
        std::string archieve_path_ = "";
        std::vector<std::string> files_names_;

        std::vector<std::string> ext_files_names_;
        std::string ext_archieve_name_;

        void ExtractArchiveName(std::ifstream &hamarch);
        void ExtractFilesNames (std::ifstream &hamarch);

        void ExtractArchieveName();
        void ExtractArchievePath();
        
        bool RestoreFile(std::string& file_name, int i);
    };
}  // namespace fileio
#endif