#include <iostream>
#include <fstream>
#include <io.h>

int main() {
    char path_and_mask[256];
    char search_word[100];
    struct _finddata_t file_data;
    intptr_t handle;

    std::cout << "enter path and mask: ";
    std::cin >> path_and_mask;

    std::cout << "enter word to search: ";
    std::cin >> search_word;

    handle = _findfirst(path_and_mask, &file_data);

    if (handle == -1) {
        std::cout << "no files found" << std::endl;
        return 0;
    }

    do {
        if (!(file_data.attrib & _A_SUBDIR)) {
            std::ifstream file(file_data.name);

            if (file.is_open()) {
                char buffer[1024];
                bool found = false;

                while (file >> buffer) {
                    int i = 0;
                    while (buffer[i] == search_word[i]) {
                        if (buffer[i] == '\0') {
                            found = true;
                            break;
                        }
                        i++;
                    }
                    if (found) break;
                }

                if (found) {
                    std::cout << "found in: " << file_data.name << std::endl;
                }
                else {
                    std::cout << "not found in: " << file_data.name << std::endl;
                }

                file.close();
            }
            else {
                std::cout << "could not open file: " << file_data.name << std::endl;
            }
        }
    } while (_findnext(handle, &file_data) == 0);

    _findclose(handle);
}