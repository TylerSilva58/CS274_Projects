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
            throw std::runtime_error("Opening File Failed"); 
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


            
void write_to_file(std::string filename, std::string data) {
    // Unix system call to open a file for writing, truncate or create
    // if necessary. `.c_str()` makes a `std::string` into a `const
    // char*`.
    //
    // `open()` returns a *file descriptor*, a number representing the
    // open file that is used for subsequent writes or reads.
    int fd = open(filename.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0666);

    if (fd == -1)
        throw std::runtime_error("error opening file");

    // Write the data.
    ssize_t bytes_written;

    if ((bytes_written = write(fd, data.c_str(), data.size())) == -1)
        throw std::runtime_error("error writing file");

    if (static_cast<size_t>(bytes_written) != data.size())
        throw std::runtime_error("incomplete write");

    // !!!
    // What if an exception happens right here? What happens to the file
    // descriptor?
    // !!!

    // Close the file and free the file descriptor.
    close(fd);
}

int main() {
    write_to_file("foo.txt", "This is bad foo\n");
    write_to_file("bar.txt", "This is bad bar\n");
}