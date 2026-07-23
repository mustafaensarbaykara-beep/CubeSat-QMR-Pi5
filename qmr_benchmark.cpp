#include <iostream>
#include <vector>
#include <random>
#include <chrono>

uint32_t inject_bit_flip(uint32_t original_data, int bit_position) {
    return original_data ^ (1U << bit_position);
}

uint32_t qmr_voting(const std::vector<uint32_t>& channels, bool& fault_detected, int& faulty_channel) {
    fault_detected = false;
    faulty_channel = -1;

    for (size_t i = 0; i < channels.size(); ++i) {
        int match_count = 0;
        for (size_t j = 0; j < channels.size(); ++j) {
            if (channels[i] == channels[j]) match_count++;
        }
        
        if (match_count >= 3) {
            for (size_t k = 0; k < channels.size(); ++k) {
                if (channels[k] != channels[i]) {
                    fault_detected = true;
                    faulty_channel = k;
                }
            }
            return channels[i];
        }
    }
    return 0;
}

int main() {
    const int TOTAL_TESTS = 100000; // 100 Bin Simülasyon
    int successful_isolations = 0;
    long long total_duration_ns = 0;

    uint32_t telemetry_data = 0xA5A5A5A5;
    std::mt19937 rng(42); 
    std::uniform_int_distribution<int> core_dist(0, 3);
    std::uniform_int_distribution<int> bit_dist(0, 31);

    std::cout << ">>> 100.000 Adet Yapay SEU (Bit-Flip) Testi Baslatiliyor...\n";

    for (int i = 0; i < TOTAL_TESTS; ++i) {
        std::vector<uint32_t> core_channels(4, telemetry_data);
        
        int target_core = core_dist(rng);
        int target_bit = bit_dist(rng);

        // Hata Enjekte Et
        core_channels[target_core] = inject_bit_flip(core_channels[target_core], target_bit);

        // Zaman Ölçümü ve Oylama
        bool fault_detected = false;
        int faulty_channel = -1;

        auto start = std::chrono::high_resolution_clock::now();
        uint32_t output = qmr_voting(core_channels, fault_detected, faulty_channel);
        auto end = std::chrono::high_resolution_clock::now();

        total_duration_ns += std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        // Doğrulama: Hata bulundu mu VE doğru veri kurtarıldı mı?
        if (fault_detected && faulty_channel == target_core && output == telemetry_data) {
            successful_isolations++;
        }
    }

    std::cout << "\n==================================================" << std::endl;
    std::cout << "          QMR SYSTEM BENCHMARK RESULTS            " << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "Toplam Test Sayisi    : " << TOTAL_TESTS << std::endl;
    std::cout << "Basarili Izolasyon    : " << successful_isolations << std::endl;
    std::cout << "Basari Orani (%)      : %" << (double)successful_isolations / TOTAL_TESTS * 100.0 << std::endl;
    std::cout << "Ortalama Oylama Suresi: " << (double)total_duration_ns / TOTAL_TESTS << " ns" << std::endl;
    std::cout << "==================================================" << std::endl;

    return 0;
}
