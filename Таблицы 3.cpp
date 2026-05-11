#include <iostream>
#include <string>


int simple_string_hash(const std::string& s) {
    int hash = 0;
    for (char c : s) {
        hash += static_cast<unsigned char>(c);
    }
    return hash;
}


int find_substring_light_rabin_karp(std::string source, std::string substring) {
    int n = source.length();
    int m = substring.length();

    
    if (m > n) return -1;

    
    int sub_hash = simple_string_hash(substring);

    
    int current_hash = 0;
    for (int i = 0; i < m; ++i) {
        current_hash += static_cast<unsigned char>(source[i]);
    }

   
    for (int i = 0; i <= n - m; ++i) {
        
        if (current_hash == sub_hash) {
            bool found = true;
            for (int j = 0; j < m; ++j) {
                if (source[i + j] != substring[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }

        
        
        if (i < n - m) {
            current_hash = current_hash - static_cast<unsigned char>(source[i]) + static_cast<unsigned char>(source[i + m]);
        }
    }

    return -1; 
}

int main() {
    setlocale(LC_ALL, "rus");
    std::string source;
    std::string substring;

    std::cout << "Введите строку, в которой будет осуществляться поиск: ";
    std::getline(std::cin, source);

    do {
        std::cout << "Введите подстроку, которую нужно найти: ";
        std::cin >> substring;

        int index = find_substring_light_rabin_karp(source, substring);

        if (index != -1) {
            std::cout << "Подстрока " << substring << " найдена по индексу " << index << std::endl;
        }
        else {
            std::cout << "Подстрока " << substring << " не найдена" << std::endl;
        }

    } while (substring != "exit");

    return 0;
}