#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdint>
#include <filesystem>
#include "fileio.h"

namespace fileio {

    std::string DeletePath(std::string& str) {
        std::string res = "";
        for (int i = str.size() - 1; i >= 0; i--) {
            if (str[i] == '\\' || str[i] == '/') {
                return res;
            }
            res = str[i] + res;
        }
        return res;
    }

    void File::ExtractArchieveName() {
        for (int i = archieve_path_.size() - 1; i >= 0; i--) {
            if (archieve_path_[i] == '\\' || archieve_path_[i] == '/') {
                break;
            }
            archieve_name_ = archieve_path_[i] + archieve_name_;
        }
        if (archieve_name_.size() >= 4 
            && archieve_name_.substr(archieve_name_.size() - 4) == ".haf") {
            archieve_name_ = archieve_name_.substr(0, archieve_name_.size() - 4);
        }
    }

    void File::ExtractArchievePath() {
        int count_file_name = 0;
        for (int i = archieve_path_.size() - 1; i >= 0; i--) {
            if (archieve_path_[i] == '\\' || archieve_path_[i] == '/') {
                archieve_path_ = archieve_path_.substr(0, archieve_path_.size() - count_file_name);
                return;
            }
            count_file_name++;
        }
        archieve_path_ = "";
    }

    int File::GetExistingArchieveFileNumber() {
        return ext_files_names_.size();
    }

    std::string File::GetExistingArchieveFileName(int i) {
        return ext_files_names_[i];
    }

    bool File::CreateArchieve() {
        std::ofstream hamarch(archieve_path_ + archieve_name_ + ".haft", std::ios::binary | std::ios::trunc);
        if (!hamarch.is_open()) {
            return false;
        }
        hamarch.close();
        return true;
    }

    bool File::IsArchieveExist() {
        std::ifstream hamarch(archieve_path_ + archieve_name_ + ".haf", std::ios::out);
        if (hamarch.is_open()) {
            hamarch.close();
            return true;
        }
        return false;
    }

    void WriteHammingCode(std::ofstream& hamarch, uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
        uint8_t p1 = a ^ b ^ d;
        uint8_t p2 = a ^ c ^ d;
        uint8_t p3 = b ^ c ^ d;

        uint8_t res = 0;
        res = res | (p1 << 0);
        res = res | (p2 << 1);
        res = res | (a << 2);
        res = res | (p3 << 3);
        res = res | (b << 4);
        res = res | (c << 5);
        res = res | (d << 6);
        hamarch.write(reinterpret_cast<const char*>(&res), 1);
    }

    bool File::WriteFileInArchieve(std::string& file_path) {
        std::ofstream hamarch(archieve_path_ + archieve_name_ + ".haft", std::ios::binary | std::ios::out | std::ios::app);
        uint8_t file_meta_number = 1 << 7;
        hamarch.write(reinterpret_cast<const char*>(&file_meta_number), 1);

        std::ifstream file(file_path, std::ios::binary | std::ios::in);
        if (!file.is_open()) {
            hamarch.close();
            std::filesystem::remove(archieve_path_ + archieve_name_ + ".haft");
            return false;
        }
        uint8_t byte;
        while (file.read(reinterpret_cast<char*>(&byte), 1)) {
            WriteHammingCode(hamarch, (byte >> 7) & 1u, (byte >> 6) & 1u, (byte >> 5) & 1u, (byte >> 4) & 1u);
            WriteHammingCode(hamarch, (byte >> 3) & 1u, (byte >> 2) & 1u, (byte >> 1) & 1u, byte & 1u);
        }
        file.close();
        hamarch.close();
        files_names_.push_back(DeletePath(file_path));
        return true;
    }
    
    void File::WriteMetadata() {
        uint8_t metadata_indecator = 0b11111111u;
        std::ofstream hamarch(archieve_path_ + archieve_name_ + ".haft", std::ios::binary | std::ios::out | std::ios::app);
        hamarch.write(reinterpret_cast<const char*>(&metadata_indecator), 1);
        hamarch.write(archieve_name_.c_str(), archieve_name_.size() + 1);
        metadata_indecator = 0b00000001u;
        for (int i = 0; i < files_names_.size(); i++) {
            hamarch.write(reinterpret_cast<const char*>(&metadata_indecator), 1);
            hamarch.write(files_names_[i].c_str(), files_names_[i].size() + 1);
            metadata_indecator += 1;
        }
        metadata_indecator = 0b11111111u;
        hamarch.write(reinterpret_cast<const char*>(&metadata_indecator), 1);
        hamarch.close();
        std::filesystem::rename(archieve_path_ + archieve_name_ + ".haft",
             archieve_path_ + archieve_name_ + ".haf");
    }

    void File::DisplayFilesList() {
        if (ext_files_names_.empty()) {
            ExtractFileNames();
        }
        std::cout << ext_archieve_name_ << ".haf :" << std::endl;
        for (int i = 0; i < ext_files_names_.size(); i++) {
            std::cout << ext_files_names_[i] << std::endl;
        }
    }

    void File::ExtractArchiveName(std::ifstream &hamarch) {
        uint8_t byte;
        std::string archieve_name = "";
        while (hamarch.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
            if (static_cast<char>(byte) == '\0') {
                ext_archieve_name_ = archieve_name;
                return;
            }
            archieve_name = archieve_name + static_cast<char>(byte);
        }
    }

    void File::ExtractFilesNames (std::ifstream &hamarch) {
        bool is_number = true;
        std::string file = "";
        uint8_t byte;
        while (hamarch.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
            if (byte == 0b11111111u && is_number) {
                break;
            }
            if (is_number) {
                is_number = false;
                continue;
            }
            if (static_cast<char>(byte) != '\0') {
                file = file + static_cast<char>(byte);
            }
            else {
                ext_files_names_.push_back(file);
                file = "";
                is_number = true;
            }
        }
    }

    void File::ExtractFileNames() {
        std::ifstream hamarch(archieve_path_ + archieve_name_ + ".haf", std::ios::binary | std::ios::in);
        uint8_t byte;
        while (hamarch.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
            if (byte == 0b11111111u) {
                break;
            }
        }
        ExtractArchiveName(hamarch);
        ExtractFilesNames(hamarch);
    }

    void Shift(std::ifstream& prev_arch, int i) {
        uint8_t byte = 0;
        int j = i;
        while (prev_arch.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
            if ((byte >> 7) == 1u) {
                if (j == 0) {
                    return;
                }
                j--;
            }
        }
    }

    void File::WriteFromArchieve(std::string file_name, int i) {
        std::ifstream prev_arch(archieve_path_ + archieve_name_ + ".haf", std::ios::binary | std::ios::in);
        Shift(prev_arch, i);
        std::ofstream hamarch(archieve_path_ + archieve_name_ + ".haft", std::ios::binary | std::ios::out | std::ios::app);
        uint8_t metadata_indecator = 1 << 7;
        hamarch.write(reinterpret_cast<const char*>(&metadata_indecator), 1);
        files_names_.push_back(file_name);
        uint8_t byte = 0;
        while (prev_arch.read(reinterpret_cast<char*>(&byte), sizeof(uint8_t))) {
            if ((byte >> 7) == 1u) {
                prev_arch.close();
                hamarch.close();
                return;
            }
            hamarch.write(reinterpret_cast<const char*>(&byte), sizeof(uint8_t));
        }
    }

    uint8_t ReadHammingCode (uint8_t& byte) {
        uint8_t p1 = (byte >> 0) & 1u;
        uint8_t p2 = (byte >> 1) & 1u;
        uint8_t a  = (byte >> 2) & 1u;
        uint8_t p3 = (byte >> 3) & 1u;
        uint8_t b  = (byte >> 4) & 1u;
        uint8_t c  = (byte >> 5) & 1u;
        uint8_t d  = (byte >> 6) & 1u;

        uint8_t s1 = p1 ^ a ^ b ^ d;
        uint8_t s2 = p2 ^ a ^ c ^ d;
        uint8_t s3 = p3 ^ b ^ c ^ d;

        uint8_t error_pos = (s3 << 2) | (s2 << 1) | s1;

        if (error_pos != 0) {
            byte ^= (1 << (error_pos - 1));
        }

        return (((byte >> 2) & 1) << 3) |
                (((byte >> 4) & 1) << 2) |
                (((byte >> 5) & 1) << 1) |
                ((byte >> 6) & 1);
    }

    bool File::RestoreFile(std::string& file_name, int i) {
        std::ifstream hamarc(archieve_path_ + archieve_name_ + ".haf", std::ios::binary | std::ios::in);
        Shift(hamarc, i);
        std::ofstream file(file_name, std::ios::binary | std::ios::out);
        uint8_t byte1;
        uint8_t byte2;
        uint8_t out = 0;
        while (hamarc.read(reinterpret_cast<char*>(&byte1), sizeof(uint8_t))) {
            if ((byte1 >> 7) == 1u) {
                file.close();
                hamarc.close();
                return true;
            }
            hamarc.read(reinterpret_cast<char*>(&byte2), sizeof(uint8_t));
            out = (ReadHammingCode(byte1) << 4) | ReadHammingCode(byte2);
            file.write(reinterpret_cast<char*>(&out), sizeof(uint8_t));
        }
        return true;
    }

    bool File::ExtractFileFromArchieve(std::string file_name) {
        for (int i = 0; i < ext_files_names_.size(); i++) {
            if (file_name == ext_files_names_[i]) {
                return RestoreFile(file_name, i);
            }
        }
        return false;
    }
}  // namespace fileio