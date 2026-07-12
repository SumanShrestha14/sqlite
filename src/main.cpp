#include <iostream>
#include <fstream>
using namespace std;

uint16_t read_uint16_be(ifstream& file, streampos offset) {
    file.seekg(offset);
    unsigned char buf[2];
    file.read(reinterpret_cast<char*>(buf), 2);
    return (static_cast<uint16_t>(buf[0]) << 8) | buf[1];
}

int main(int argc, char* argv[]) {
    cout << unitbuf;
    cerr << unitbuf;

    cerr << "Logs from your program will appear here" << endl;

    if (argc != 3) {
        cerr << "Expected two arguments" << endl;
        return 1;
    }

    string database_file_path = argv[1];
    string command = argv[2];

    if (command == ".dbinfo") {
        ifstream database_file(database_file_path, ios::binary);
        if (!database_file) {
            cerr << "Failed to open the database file" << endl;
            return 1;
        }

        database_file.seekg(16);

        char buffer[2];
        database_file.read(buffer, 2);

        unsigned short page_size = (static_cast<unsigned char>(buffer[1]) | (static_cast<unsigned char>(buffer[0]) << 8));
        unsigned short number_of_tables = read_uint16_be(database_file, 100+3);

        cout << "database page size: " << page_size << endl;
        cout << "number of tables: " << number_of_tables << endl;
    }

    return 0;
}
