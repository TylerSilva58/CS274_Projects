/* Challenge 10_1: RAII */

#include <iostream>
#include <string>
#include <stdexcept>
#include <unistd.h>
#include <fcntl.h>

class FileWriter {
private:
    int fd;

public:
    FileWriter(const std::string& filename) {
        fd = open(filename.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0666);

        if (fd == -1)
            throw std::runtime_error("error opening file");
    }

    ~FileWriter() {
        if (fd != -1)
            close(fd);
    }

    void write(const std::string& data) {
        ssize_t bytes_written;

        if ((bytes_written = ::write(fd, data.c_str(), data.size())) == -1)
            throw std::runtime_error("error writing file");

        if (static_cast<size_t>(bytes_written) != data.size())
            throw std::runtime_error("incomplete write");
    }

    FileWriter(const FileWriter&) = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    FileWriter(FileWriter&&) = delete;
    FileWriter& operator=(const FileWriter&&) = delete;
};

int main() {
    FileWriter foo("foo.txt");
    foo.write("This is bad foo\n");

    FileWriter bar("bar.txt");
    bar.write("This is bad bar\n");

}
