#include "argparser.h"
#include "hamarc.h"
#include "fileio.h"

namespace hamarc {
    void HammingArchivier::InitParser() {
        parser_.AddArgument("-f", "--file", &arch_name_, "Archieve name", nargparse::kNargsRequired);
        parser_.AddArgument(&file_, "Files", nargparse::NargsType::kNargsZeroOrMore);
        
        parser_.AddFlag("-c", "--create", &is_create_, "Creating new archieve");
        parser_.AddFlag("-l", "--list", &is_list_, "Show file list in archieve");
        parser_.AddFlag("-e", "--extract", &is_extract_, "Files to extract");
        parser_.AddFlag("-a", "--append", &is_append_, "File to append");
        parser_.AddFlag("-d", "--delete", &is_delete_, "File to delete");
        parser_.AddFlag("-A", "--concatenate", &is_concatenate_, "Concatenate");

        parser_response_ = parser_.Parse(argc_, const_cast<const char**>(argv_));
    }

    bool HammingArchivier::CheckCommandsNumber() {
        int command_count = 0;
        command_count += is_concatenate_;
        command_count += is_create_;
        command_count += is_list_;
        command_count += is_extract_;
        command_count += is_append_;
        command_count += is_delete_;
        return command_count == 1;
    }

    bool HammingArchivier::CreateNewArchieve() {
        fileio::File archieve(arch_name_);
        archieve.CreateArchieve();
        for (int i = 0; i < parser_.GetRepeatedCount("Files"); i++) {
            std::string file_path;
            parser_.GetRepeated("Files", i, &file_path);
            if (!archieve.WriteFileInArchieve(file_path)) {
                return false;
            }
        }
        archieve.WriteMetadata();
        return true;
    }

    bool HammingArchivier::ConcatenateArhchieves() {
        fileio::File archieve(arch_name_);
        archieve.CreateArchieve();
        for (int i = 0; i < parser_.GetRepeatedCount("Files"); i++) {
            std::string prev_arch_name;
            parser_.GetRepeated("Files", i, &prev_arch_name);
            fileio::File prev_arch(prev_arch_name);
            if (!prev_arch.IsArchieveExist()) {
                return false;
            }
            prev_arch.ExtractFileNames();
            for (int j = 0; j < prev_arch.GetExistingArchieveFileNumber(); j++) {
                archieve.WriteFromArchieve(prev_arch.GetExistingArchieveFileName(j), j);
            }
        }
        archieve.WriteMetadata();
        return true;
    }

    bool HammingArchivier::DisplayFilesList() {
        fileio::File archieve(arch_name_);
        if (!archieve.IsArchieveExist()) {
            return false;
        }
        archieve.DisplayFilesList();
        return true;
    }

    
    bool HammingArchivier::ExtractFiles() {
        int files_count = parser_.GetRepeatedCount("Files");
        fileio::File archieve(arch_name_);
        archieve.ExtractFileNames();
        if (files_count == 0) {
            archieve.ExtractFileNames();
            files_count = archieve.GetExistingArchieveFileNumber();
            for (int i = 0; i < files_count; i++) {
                std::string filename = archieve.GetExistingArchieveFileName(i);
                if (!archieve.ExtractFileFromArchieve(filename)) {
                    return false;
                }
            }
            return true;
        }
        for (int i = 0; i < files_count; i++) {
            std::string file_name;
            parser_.GetRepeated("Files", i, &file_name);
            if (!archieve.ExtractFileFromArchieve(file_name)) {
                return false;
            }
        }
        return true;
    }

    bool HammingArchivier::AppendFile() {
        fileio::File archieve(arch_name_);
        archieve.CreateArchieve();
        archieve.ExtractFileNames();
        for (int i = 0; i < archieve.GetExistingArchieveFileNumber(); i++) {
            archieve.WriteFromArchieve(archieve.GetExistingArchieveFileName(i), i);
        }
        for (int i = 0; i < parser_.GetRepeatedCount("Files"); i++) {
            std::string file_path;
            parser_.GetRepeated("Files", i, &file_path);
            if (!archieve.WriteFileInArchieve(file_path)) {
                return false;
            }
        }
        archieve.WriteMetadata();
        return true;
    }

    bool HammingArchivier::IsDelete(std::string& file_name) {
        for (int i = 0; i < parser_.GetRepeatedCount("Files"); i++) {
            std::string delete_file;
            parser_.GetRepeated("Files", i, &delete_file);
            if (file_name == delete_file) {
                return true;
            }
        }
        return false;
    }

    bool HammingArchivier::DeleteFile() {
        fileio::File archieve(arch_name_);
        archieve.CreateArchieve();
        archieve.ExtractFileNames();
        for (int i = 0; i < archieve.GetExistingArchieveFileNumber(); i++) {
            std::string file_name = archieve.GetExistingArchieveFileName(i);
            if (!IsDelete(file_name)) {
                archieve.WriteFromArchieve(file_name, i);
            }
        }
        archieve.WriteMetadata();
        return true;
    }

    bool HammingArchivier::Run() {
        if(!(CheckCommandsNumber() && parser_response_)) {
            return false;
        }
        if (is_concatenate_) {
            return ConcatenateArhchieves();
        }
        else if (is_create_) {
            return CreateNewArchieve();
        }
        else if (is_list_) {
            return DisplayFilesList();
        }
        else if (is_extract_) {
            return ExtractFiles();
        }
        else if (is_append_) {
            return AppendFile();
        }
        else if (is_delete_) {
            return DeleteFile();
        }
        return false;
    }
}  // namespace hamarc