#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>
#include <cstddef>
#include <cstring>
#include <charconv>
#include <algorithm>
#include <stdexcept>

using vec = std::vector<double>;
using mat = std::vector<vec>;

namespace fs = std::filesystem;
const fs::path project_root = PROJECT_ROOT_DIR;
const std::string data_dir_name = "data";
const std::string plots_dir_name = "plots";

const fs::path data_in_dir = project_root / data_dir_name / "input";

/**
 * @brief Tworzy główne katalogi data/ i plots/
 * @param clear_data Jeśli true, usuwa wszystkie pliki w katalogu data/
 * @param clear_plots Jeśli true, usuwa wszystkie pliki w katalogu plots/
 */
inline void 
prepare_directories(bool clear_data = false, bool clear_plots = false) 
{
    const fs::path data_dir = project_root / data_dir_name;
    const fs::path plots_dir = project_root / plots_dir_name;

    fs::create_directories(data_dir);
    fs::create_directories(plots_dir);

    if (clear_data) {
        for (const auto& entry : fs::directory_iterator(data_dir))
            fs::remove_all(entry);
    }

    if (clear_plots) {
        for (const auto& entry : fs::directory_iterator(plots_dir))
            fs::remove_all(entry);
    }
}

/**
 * @brief Przygotowuje plik tekstowy do zapisu, filename może zawierać podkatalogi
 * @param filename Ścieżka do pliku względem katalogu data/
 * @return std::ofstream gotowy do zapisu
 * @example:
 *   "wyniki.dat"
 *   "zad_1/wyniki.dat"
 *   "data/zad_1/part_A/wyniki.dat"
 */
inline std::ofstream 
prepare_data_file(const std::string& filename)
{
    const fs::path filepath = project_root / data_dir_name / filename;
    fs::create_directories(filepath.parent_path());
    std::ofstream file(filepath);
    if (!file)
        throw std::runtime_error("Nie można otworzyć pliku: " + filepath.string());

    return file;
}


/**
 * @brief Wczytuje wielokolumnowy plik tekstowy (szybciej)
 * @details Wczytuje cały plik do pamięci
 * @param filename Ścieżka do pliku
 * @param skip_rows Liczba wierszy do pominięcia na początku pliku
 * @return Wektor kolumn, każda kolumna jest wektorem <double>
 */
inline std::vector<std::vector<double>> 
read_text_columns(const std::string& filename, size_t skip_rows = 0)
{
    // Otwieramy plik w trybie binarnym od razu na końcu (std::ios::ate), aby poznać jego dokładny rozmiar
    std::ifstream f(filename, std::ios::binary | std::ios::ate);
    if (!f)
        throw std::runtime_error("Nie można otworzyć pliku: " + filename);

    const std::streamsize size = f.tellg();
    if (size <= 0)
        return {};

    // Wczytujemy cały plik jednym strzałem do RAM-u
    std::string buffer(static_cast<size_t>(size), '\0');
    f.seekg(0, std::ios::beg);
    if (!f.read(buffer.data(), size))
        throw std::runtime_error("Błąd odczytu pliku: " + filename);
    f.close();
    // std::cout << "Dane poprawnie wczytane do pamięci, plik został zamknięty.\n";

    // wyliczamy rozmiar do rezerwacji
    const size_t total_rows = std::count(buffer.begin(), buffer.end(), '\n') + 1;
    const size_t expected_rows = (total_rows > skip_rows) ? (total_rows - skip_rows) : 0;

    std::vector<std::vector<double>> cols;
    const char* ptr = buffer.data();
    const char* const end = ptr + buffer.size();
    size_t row = 0;

    while (ptr < end)
    {
        // Znajdujemy koniec bieżącej linii
        const char* line_end = static_cast<const char*>(std::memchr(ptr, '\n', end - ptr));
        if (!line_end) 
            line_end = end;

        if (row++ >= skip_rows)
        {
            const char* line_ptr = ptr;
            size_t col_idx = 0;
            const bool is_first_data_row = cols.empty();

            while (line_ptr < line_end)
            {
                // Pomijamy białe znaki w obrębie linii
                while (line_ptr < line_end && (*line_ptr == ' ' || *line_ptr == '\t' || *line_ptr == '\r'))
                    ++line_ptr;

                if (line_ptr == line_end) 
                    break;

                double v;
                auto [next_ptr, ec] = std::from_chars(line_ptr, line_end, v);

                if (ec != std::errc()) 
                    break;

                if (is_first_data_row)
                {
                    cols.emplace_back();
                    cols.back().reserve(expected_rows);
                }
                else if (col_idx >= cols.size())
                {
                    break; // Ignorujemy nadmiarowe kolumny
                }

                cols[col_idx++].push_back(v);
                line_ptr = next_ptr;
            }
        }

        // Przesuwamy wskaźnik na początek kolejnej linii
        ptr = (line_end < end) ? (line_end + 1) : end;
    }

    return cols; 
}

/**
 * @brief Wczytuje wielokolumnowy plik tekstowy (wolniej)
 * @details getline + istringstream
 * @param filename Ścieżka do pliku
 * @param skip_rows Liczba wierszy do pominięcia na początku pliku
 * @return Wektor kolumn, każda kolumna jest wektorem <double>
 */
inline std::vector<std::vector<double>> 
read_text_columns_stream(const std::string& filename, size_t skip_rows = 0)
{
    std::ifstream file(filename);

    if (!file)
        throw std::runtime_error("Nie można otworzyć pliku: " + filename);

    std::vector<std::vector<double>> cols;
    std::string line;
    size_t row = 0;

    while (std::getline(file, line))
    {
        if (row++ < skip_rows)
            continue;

        std::istringstream iss(line);
        double v;
        std::vector<double> vals;

        while (iss >> v)
            vals.push_back(v);

        if (vals.empty())
            continue;

        if (cols.empty())
            cols.resize(vals.size());

        for (size_t i = 0; i < vals.size() && i < cols.size(); ++i)
            cols[i].push_back(vals[i]);
    }

    return cols;
}

/**
 * @brief Tworzy nowy plik z pominięciem określonej liczby wierszy
 * @param filename Ścieżka do pliku wejściowego
 * @param skip_rows Liczba wierszy do pominięcia na początku pliku
 * @return Ścieżka do nowego pliku z pominiętymi wierszami
 */
inline fs::path skip_rows_to_file(const std::string& filename, size_t skip_rows)
{
    const fs::path in_path = data_in_dir / filename;

    // stem() to nazwa bez rozszerzenia
    const fs::path out_path = in_path.parent_path() /
        (in_path.stem().string() + "_skip" + std::to_string(skip_rows) + ".dat");

    std::ifstream in(in_path);
    if (!in) {
        std::cerr << "Nie można otworzyć: " << in_path << "\n";
        return {};
    }

    std::ofstream out(out_path);
    if (!out) {
        std::cerr << "Nie można zapisać: " << out_path << "\n";
        return {};
    }

    std::string line;
    size_t row = 0;
    while (std::getline(in, line)) {
        if (row++ < skip_rows)
            continue;
        out << line << '\n';
    }

    if (row <= skip_rows) {
        std::cerr << "Plik ma tylko " << row << " wierszy, nie można pominąć " << skip_rows << "\n";
        return {};
    }
    
    return out_path;
}

/**
 * @brief Wyciąga parametr z nazwy pliku, np. "_od_0_4.75000_skip100151" -> "4.75000"
 * @param filename Nazwa pliku
 * @return Parametr jako string, lub pusty string jeśli nie znaleziono
 */
inline std::string extract_param(const std::string& filename)
{
    const std::string stem = fs::path(filename).stem().string(); // bez ".dat"
    const std::string begin_tag = "_od_0_";
    const std::string end_tag   = "_skip";

    const size_t b = stem.find(begin_tag);
    const size_t e = stem.find(end_tag);
    if (b == std::string::npos || e == std::string::npos || e <= b + begin_tag.size())
        // std::cout << "Nie znaleziono wzorca dla: " << filename << "\n";
        return "";

    const size_t start = b + begin_tag.size();
    return stem.substr(start, e - start);
}