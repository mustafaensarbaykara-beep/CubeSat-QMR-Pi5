#include <iostream>
#include <cassert>
#include <cstdint>

// QMR Voter logic test function
uint32_t qmr_vote(uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3) {
    if (c0 == c1 && (c0 == c2 || c0 == c3)) return c0;
    if (c1 == c2 && c1 == c3) return c1;
    if (c2 == c3 && c2 == c0) return c2;
    return c0; // Default fallback / error recovery
}

void test_consensus_no_seu() {
    assert(qmr_vote(0xA5A5, 0xA5A5, 0xA5A5, 0xA5A5) == 0xA5A5);
    std::cout << "[PASS] Test Consensus No SEU\n";
}

void test_seu_single_bit_flip() {
    assert(qmr_vote(0xA5A5, 0xB5A5, 0xA5A5, 0xA5A5) == 0xA5A5); // Core 1 corrupted
    assert(qmr_vote(0xA5A5, 0xA5A5, 0x0000, 0xA5A5) == 0xA5A5); // Core 2 corrupted
    std::cout << "[PASS] Test SEU Single Bit-Flip Isolation\n";
}

int main() {
    std::cout << "--- RUNNING QMR UNIT TEST SUITE ---\n";
    test_consensus_no_seu();
    test_seu_single_bit_flip();
    std::cout << "ALL UNIT TESTS PASSED SUCCESSFULLY!\n";
    return 0;
}
