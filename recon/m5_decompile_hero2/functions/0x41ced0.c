// rea decompile_all
// name: FUN_0041ced0
// address: 0x41ced0
// body: available
// range: 0x41ced0-0x41d1d2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041ced0(void)

{
  float fVar1;
  uint uVar2;
  int unaff_ESI;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_10;
  
  *(undefined4 *)(unaff_ESI + 0xf2c) = 0;
  local_2c = 0.0;
  local_30 = 0.0;
  local_28 = -100.0;
  local_24 = 0.0;
  local_38 = *(float *)(unaff_ESI + 0x1c8) * 0.5 +
             *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
  local_1c = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10);
  local_34 = local_1c + 1.0;
  local_20 = local_38;
  uVar2 = FUN_0043b5b0(&local_38,&local_28,0x20);
  if ((char)uVar2 != '\0') {
    if (0.0 < local_10 * 100.0) {
      local_2c = local_10 * 100.0;
    }
    local_20 = 100.0;
    local_1c = 0.0;
    local_38 = *(float *)(unaff_ESI + 0x1c8) * 0.5 +
               *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
    local_34 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10);
    local_24 = local_34 + 1.0;
    local_28 = local_38;
    uVar2 = FUN_0043b5b0(&local_28,&local_20,0x20);
    if ((char)uVar2 != '\0') {
      if (0.0 < local_10 * 100.0) {
        local_30 = local_10 * 100.0;
      }
      local_20 = -100.0;
      local_1c = 0.0;
      local_38 = *(float *)(unaff_ESI + 0x1c8) * 0.5 +
                 *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
      local_34 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
                 *(float *)(unaff_ESI + 0x1cc);
      local_24 = local_34 + 1.0;
      local_28 = local_38;
      uVar2 = FUN_0043b5b0(&local_28,&local_20,0x20);
      if ((char)uVar2 != '\0') {
        if (local_2c < local_10 * 100.0) {
          local_2c = local_10 * 100.0;
        }
        local_20 = 100.0;
        local_1c = 0.0;
        local_38 = *(float *)(unaff_ESI + 0x1c8) * 0.5 +
                   *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
        local_34 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
                   *(float *)(unaff_ESI + 0x1cc);
        local_24 = local_34 + 1.0;
        local_28 = local_38;
        uVar2 = FUN_0043b5b0(&local_28,&local_20,0x20);
        if ((char)uVar2 != '\0') {
          if (local_30 < local_10 * 100.0) {
            local_30 = local_10 * 100.0;
          }
          fVar1 = local_2c + local_30;
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),
                           (ushort)(fVar1 < 100.0) << 8 | (ushort)NAN(fVar1) << 10 |
                           (ushort)(fVar1 == 100.0) << 0xe);
          if (fVar1 < 100.0 || (fVar1 == 100.0) != 0) {
            *(float *)(unaff_ESI + 0xf2c) =
                 *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc) +
                 *(float *)(unaff_ESI + 0x1c8) * 0.5 + (local_30 - local_2c) * 0.5;
            return CONCAT31((int3)(uVar2 >> 8),1);
          }
        }
      }
    }
  }
  return uVar2 & 0xffffff00;
}

