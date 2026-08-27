// Skip LTO so emulators and flash-cart scanners can find the GBATEK id.
// Literal "SRAM_Vnnn" is what GBATEK recommends (word-aligned, zero-padded).
alignas(4) volatile const char SAVE_ID[12] = "SRAM_Vnnn";
