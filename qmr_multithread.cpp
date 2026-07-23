#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <random>
#include <bitset>
#include <pthread.h>
#include <sched.h>

constexpr int NUM_CORES = 4;

// Paylaşımlı Hat Durumu (Shared State)
struct CoreData {
    uint32_t telemetry_value;
    std::atomic<bool> ready{false};
};

std::vector<CoreData> core_outputs(NUM_CORES);
uint32_t base_telemetry = 0xA5A5A5A5;

// Çekirdeğe kilitlenmiş Thread Fonksiyonu
void core_worker(int core_id, bool inject_error, int bit_pos) {
    // Thread'i ilgili fiziksel CPU çekirdeğine sabitle (Thread Affinity)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);

    uint32_t data = base_telemetry;

    // Eğer bu çekirdeğe kozmik ışın vurduysa bit-flip yap
    if (inject_error) {
        data ^= (1U << bit_pos);
    }

    core_outputs[core_id].telemetry_value = data;
    core_outputs[core_id].ready.store(true, std::memory_order_release);
}

// QMR Oylama Mekanizması (Main Thread üzerinde)
uint32_t qmr_voting(const std::vector<uint32_t>& data, bool& fault_detected, int& faulty_core) {
    fault_detected = false;
    faulty_core = -1;

    for (int i = 0; i < NUM_CORES; ++i) {
        int match_count = 0;
        for (int j = 0; j < NUM_CORES; ++j) {
            if (data[i] == data[j]) match_count++;
        }

        if (match_count >= 3) { // 3/4 Çoğunluk Kararı
            for (int k = 0; k < NUM_CORES; ++k) {
                if (data[k] != data[i]) {
                    fault_detected = true;
                    faulty_core = k;
                }
            }
            return data[i];
        }
    }
    return 0; // Kilitlenme / Kararsızlık
}

int main() {
    std::cout << "==================================================" << std::endl;
    std::cout << "  CubeSat OBC Multi-Threaded Parallel QMR System  " << std::endl;
    std::cout << "==================================================" << std::endl;

    std::mt19937 rng(1337);
    std::uniform_int_distribution<int> core_dist(0, NUM_CORES - 1);
    std::uniform_int_distribution<int> bit_dist(0, 31);

    int target_core = core_dist(rng);
    int target_bit = bit_dist(rng);

    std::cout << "\n[CONFIG] 4 Paralel Thread Pi 5 Çekirdeklerine Sabitleniyor..." << std::endl;
    std::cout << "[SIMULATION] Core " << target_core << " üzerine Bit " << target_bit << " için SEU Enjekte Edilecek.\n" << std::endl;

    std::vector<std::thread> threads;
    auto start_time = std::chrono::high_resolution_clock::now();

    // 4 Ayrı Fiziksel Çekirdekte Thread Başlat
    for (int i = 0; i < NUM_CORES; ++i) {
        bool should_inject = (i == target_core);
        threads.emplace_back(core_worker, i, should_inject, target_bit);
    }

    // Thread'lerin bitmesini bekle (Join)
    for (auto& t : threads) {
        t.join();
    }

    // Çekirdeklerden gelen verileri topla
    std::vector<uint32_t> gathered_data(NUM_CORES);
    for (int i = 0; i < NUM_CORES; ++i) {
        gathered_data[i] = core_outputs[i].telemetry_value;
        std::cout << "  Core " << i << " Output: 0x" << std::hex << gathered_data[i]
                  << " (Binary: " << std::bitset<32>(gathered_data[i]) << ")" << std::endl;
    }

    // QMR Oylaması Yap
    bool fault_detected = false;
    int faulty_core = -1;
    uint32_t safe_output = qmr_voting(gathered_data, fault_detected, faulty_core);

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();

    std::cout << "\n--------------------------------------------------" << std::endl;
    if (fault_detected) {
        std::cout << "[SUCCESS] Paralel İzolasyon Başarılı!" << std::endl;
        std::cout << "--> Hatalı Çekirdek  : Core " << faulty_core << " İZOLE EDİLDİ." << std::endl;
        std::cout << "--> Güvenli Çıktı    : 0x" << std::hex << safe_output << std::endl;
        std::cout << "--> Toplam Süre      : " << std::dec << duration << " ns" << std::endl;
    }
    std::cout << "--------------------------------------------------" << std::endl;

    return 0;
}
