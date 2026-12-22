// rea decompile_all
// name: FUN_00448450
// address: 0x448450
// body: available
// range: 0x448450-0x448606 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00448450(void)

{
  float fVar1;
  uint uVar2;
  int in_ECX;
  
  switch(*(undefined4 *)(in_ECX + 500)) {
  case 0:
    if ((int)(uint)*(ushort *)(in_ECX + 0x1ea) < *(int *)(in_ECX + 0x1f8)) {
      *(undefined4 *)(in_ECX + 500) = 1;
      *(undefined4 *)(in_ECX + 0x1f8) = 0;
      *(undefined4 *)(in_ECX + 0x1d0) = 0;
      *(undefined4 *)(in_ECX + 0x1d4) = 0;
      FUN_00496eb0();
      FUN_004086f0("PRESS_START",0x3f800000);
    }
    break;
  case 1:
    if ((int)(uint)*(ushort *)(in_ECX + 0x1e4) < *(int *)(in_ECX + 0x1f8)) {
      *(undefined4 *)(in_ECX + 500) = 2;
      *(undefined4 *)(in_ECX + 0x1f8) = 0;
      *(undefined4 *)(in_ECX + 0x1d0) = 0;
      *(undefined4 *)(in_ECX + 0x1d4) = 0;
      FUN_00496eb0();
      FUN_004086f0("PRESS_STOP",0x3f800000);
      break;
    }
    fVar1 = (float)*(int *)(in_ECX + 0x1f8) / (float)*(ushort *)(in_ECX + 0x1e4);
    goto LAB_004485db;
  case 2:
    if ((int)(uint)*(ushort *)(in_ECX + 0x1e8) < *(int *)(in_ECX + 0x1f8)) {
      *(undefined4 *)(in_ECX + 500) = 3;
      *(undefined4 *)(in_ECX + 0x1f8) = 0;
      *(undefined4 *)(in_ECX + 0x1d0) = 0;
      *(undefined4 *)(in_ECX + 0x1d4) = 0;
      FUN_004086a0(in_ECX + 0x1fc,0x3f800000);
    }
    break;
  case 3:
    uVar2 = (uint)*(ushort *)(in_ECX + 0x1e6);
    if ((int)uVar2 < *(int *)(in_ECX + 0x1f8)) {
      *(undefined4 *)(in_ECX + 500) = 0;
      *(undefined4 *)(in_ECX + 0x1f8) = 0;
      *(undefined4 *)(in_ECX + 0x1d0) = 0;
      *(undefined4 *)(in_ECX + 0x1d4) = 0;
      FUN_00496eb0();
      break;
    }
    fVar1 = (float)(int)(uVar2 - *(int *)(in_ECX + 0x1f8)) / (float)uVar2;
LAB_004485db:
    FUN_00448720(fVar1);
  }
  *(int *)(in_ECX + 0x1f8) = *(int *)(in_ECX + 0x1f8) + 10;
  FUN_00408640(in_ECX + 0x1fc,0x3f800000);
  return;
}

