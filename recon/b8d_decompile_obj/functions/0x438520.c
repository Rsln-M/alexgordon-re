// rea decompile_all
// name: FUN_00438520
// address: 0x438520
// body: available
// range: 0x438520-0x438768 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00438520(float *param_1,undefined4 param_2,float *param_3,undefined4 param_4)

{
  float fVar1;
  uint uVar2;
  undefined1 local_104 [260];
  
  uVar2 = FUN_00439130();
  if ((char)uVar2 != '\0') {
    uVar2 = FUN_00439130();
    if ((char)uVar2 != '\0') {
      uVar2 = FUN_00439130();
      if ((char)uVar2 != '\0') {
        uVar2 = FUN_00439130();
        if ((char)uVar2 != '\0') {
          uVar2 = FUN_004392c0(local_104,4,param_4);
          if ((char)uVar2 != '\0') {
            fVar1 = *param_3 * (param_1[3] - param_1[1]) + param_3[1] * -(param_1[2] - *param_1);
            if (fVar1 < 0.0) {
              *param_3 = -*param_3;
              param_3[1] = -param_3[1];
            }
            return CONCAT31((int3)(CONCAT22((short)(uVar2 >> 0x10),
                                            (ushort)(fVar1 < 0.0) << 8 | (ushort)NAN(fVar1) << 10 |
                                            (ushort)(fVar1 == 0.0) << 0xe) >> 8),1);
          }
        }
      }
    }
  }
  return uVar2 & 0xffffff00;
}

