#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "config.hpp"
#include "math_utils.hpp"
#include "phase_space.hpp"

namespace pq_modes
{
    // POLECONE
    const std::vector<std::string> files = {
        "4750/y_266_11_od_0_4.75000.out", // punkt staly
        "6000/y_266_11_od_0_6.00000.out", // quasiperiodyczne
        "7500/y_266_11_od_0_7.50000.out", // periodyczne
        "8390/y_266_11_od_0_8.39000.out", // chaos
    };

    void run_pq_k()
    {
        // for (const auto& file : files) {   
        //     std::cout << "Przetwarzam: " << file << '\n';
        //     const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        //     const auto out_dir = fs::path(file).parent_path().string();
        //     for (size_t col = 0; col < data.size(); ++col) {
        //         std::cout << col + 1 << " ";
        //         phase_space::run_pq(data[col], math_utils::correlation, true /*center*/, 
        //                             out_dir, col, std::vector<double>{1.0} /*c value*/);
        //     }
        //     std::cout << std::endl;
        // }
    }

    void run_pq_dtheta()
    {
        // for (const auto& file : files) {
        //     std::cout << "Przetwarzam: " << file << '\n';
        //     const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        //     const auto out_dir = fs::path(file).parent_path().string();
        //     for (size_t col = 0; col < data.size(); ++col) {
        //         std::cout << col + 1 << " ";
        //         phase_space::run_pq_dtheta(data[col], math_utils::correlation, true /*center*/,
        //                                     out_dir, col, std::vector<double>{1.0} /*c value*/);
        //     }
        //     std::cout << std::endl;
        // }
    }

    void run_k_vs_nc()
    {
        // const std::vector<size_t> nc_list = {50, 75, 100, 125, 150};
        // for (const auto& file : std::vector<std::string>{files[0], files[1]}) {
        //     std::cout << "Przetwarzam: " << file << '\n';
        //     const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        //     const auto out_dir = fs::path(file).parent_path().string();
        //     for (size_t col = 0; col < data.size(); ++col) {
        //         std::cout << "Kolumna " << col + 1 << ":\n";
        //         phase_space::run_k_vs_nc(data[col], math_utils::correlation, true, out_dir, col, nc_list, 42);
        //     }
        //     std::cout << std::endl;
        // }
    }

    void run_k_reg()
    {
        // const auto& file = files[0];
        // std::cout << "Przetwarzam: " << file << '\n';
        // const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        // const auto out_dir = fs::path(file).parent_path().string();
        // const vec c_values = [&]{
        //     vec c = math_utils::uniform(NC, C_MIN, C_MAX);
        //     std::sort(c.begin(), c.end());
        //     return c;
        // }();
        // for (size_t col = 0; col < data.size(); ++col) {
        //     std::cout << col + 1 << " ";
        //     const vec phi = phase_space::center_data(data[col]);
        //     const size_t n_cut = phi.size() / 10;
        //     vec k_values(c_values.size());
        //     for (size_t i = 0; i < c_values.size(); ++i)
        //         k_values[i] = phase_space::calc_k(phi, c_values[i], n_cut, math_utils::regression);
        //     auto f = prepare_data_file(out_dir + "/K_reg/K_reg_col_" + std::to_string(col + 1) + ".dat");
        //     f << "# c\tK\n";
        //     for (size_t i = 0; i < c_values.size(); ++i)
        //         f << c_values[i] << '\t' << k_values[i] << '\n';
        // }
        // std::cout << std::endl;
    }

    void run_pq_dtheta_fixed_c()
    {
        // std::ifstream fc(data_in_dir / "c_values.dat");
        // if (!fc) 
        //     throw std::runtime_error("Nie mozna otworzyc data/c_values.dat");
        // std::vector<double> c_fixed;
        // double val;
        // while (fc >> val) 
        //     c_fixed.push_back(val);

        // auto file = files[0]; 
        // std::cout << "Przetwarzam: " << file << '\n';
        // const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        // const auto out_dir = fs::path(file).parent_path().string();
        // for (size_t col = 0; col < data.size(); ++col) {
        //     std::cout << col + 1 << " ";
        //     phase_space::run_pq_dtheta(data[col], math_utils::correlation, true, out_dir, col, c_fixed);
        // }
        // std::cout << std::endl;
    }

    void run_plus_minus()
    {
        // for (const auto& file : files) {
        //     std::cout << "Przetwarzam: " << file << '\n';
        //     const auto data = read_text_columns((data_in_dir / file).string(), N_SKIP);
        //     const auto out_dir = fs::path(file).parent_path().string();
        //     for (size_t col = 0; col < data.size(); ++col) {
        //         std::cout << col + 1 << " ";
        //         phase_space::run_pq_dtheta_v2(data[col], math_utils::correlation, true,
        //                                        out_dir, col, std::vector<double>{1.0});
        //     }
        //     std::cout << std::endl;
        // }
    }

    void run_5d()
    {
        // const size_t n_scales = 25;
        // const size_t n_tail = 500;
        // std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        // for (double& e : epsilons) e = std::exp(e);

        // for (size_t fi = 0; fi < files.size(); ++fi)
        // {
        //     const std::string& filename = files[fi];
        //     const std::string input_path = "0=local/data_in/" + filename;
        //     std::vector<std::vector<double>> columns = read_text_columns(input_path, N_SKIP);

        //     if (columns.size() != 5)
        //         throw std::runtime_error("Oczekiwano 5 kolumn: " + filename);

        //     if (columns[0].size() > n_tail)
        //         for (auto& col : columns)
        //             col = std::vector<double>(col.end() - n_tail, col.end());

        //     std::cout << "  punktow: " << columns[0].size() << "\n";

        //     const std::vector<size_t> counts = box_counting::count_boxes(columns, epsilons);

        //     const std::string name = filename.substr(
        //         filename.find_last_of('/') + 1,
        //         filename.find_last_of('.') - filename.find_last_of('/') - 1
        //     );

        //     std::ofstream output = prepare_data_file("box_counting/" + name + ".out");
        //     output << std::setprecision(10);
        //     output << "# 5D Box Counting\n";
        //     output << "# eps N\n";
        //     for (size_t i = 0; i < n_scales; ++i)
        //         output << epsilons[i] << " " << counts[i] << "\n";

        //     std::cout << "Zapisano: " << name << "\n";
        // }
    }

    void run_5d_pq()
    {
        // const size_t n_scales = 25;
        // std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        // for (double& epsilon : epsilons)
        //     epsilon = std::exp(epsilon);
        // const std::vector<std::string> cases = {"4750", "6000", "7500", "8390"};

        // for (const std::string& tag : cases)
        // {
        //     for (int col = 1; col <= 5; ++col)
        //     {
        //         const fs::path input_path = project_root / "data" / "C=1" / tag / "PQ_DTheta_center" /
        //                                     ("pq_col_" + std::to_string(col) + ".dat");

        //         std::vector<std::vector<double>> columns = read_text_columns(input_path.string(), 2);

        //         if (columns.size() != 2)
        //             throw std::runtime_error("Oczekiwano 2 kolumn (P, Q): " + input_path.string());

        //         // Box Counting 2D
        //         const std::vector<size_t> counts =
        //             box_counting::count_boxes(columns, epsilons);

        //         const std::string out_name = "box_counting/pq_" + tag + "_col_" + std::to_string(col) + ".out";

        //         std::ofstream output = prepare_data_file(out_name);
        //         output << std::setprecision(10);

        //         output << "# 2D Box Counting (PQ) | " << tag << " | col " << col << "\n";
        //         output << "# eps N\n";

        //         for (size_t i = 0; i < n_scales; ++i)
        //             output << epsilons[i] << " " << counts[i] << "\n";

        //         std::cout << "Zapisano: " << out_name << "\n";
        //     }
        // }
    }

    void run(const std::string& mode)
    {
        if (mode == "pq_k")
            run_pq_k();
        else if (mode == "pq_dtheta")
            run_pq_dtheta();
        else if (mode == "k_vs_nc")
            run_k_vs_nc();
        else if (mode == "k_reg")
            run_k_reg();
        else if (mode == "pq_dtheta_fixed_c")
            run_pq_dtheta_fixed_c();
        else if (mode == "plus_minus")
            run_plus_minus();
        else if (mode == "5d")
            run_5d();
        else if (mode == "5d_pq")
            run_5d_pq();
        else
            throw std::invalid_argument("Nieznany tryb PQ: " + mode);
    }
}
