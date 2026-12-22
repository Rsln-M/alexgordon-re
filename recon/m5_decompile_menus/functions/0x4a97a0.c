// rea decompile_all
// name: FUN_004a97a0
// address: 0x4a97a0
// body: available
// range: 0x4a97a0-0x4a98b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a97a0(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0x330) == 0) {
    iVar2 = FUN_004a9730();
    iVar4 = 0;
    piVar3 = (int *)(param_1 + 0xf8);
    do {
      if (iVar2 == iVar4) {
        if ((piVar3[1] == 0) && (iVar1 = *piVar3, iVar1 < 4)) {
          if (-1 < iVar1) {
            (**(code **)(*(int *)piVar3[iVar1 + -0x15] + 0x34))(0);
          }
          (**(code **)(*(int *)piVar3[*piVar3 + -0x14] + 0x34))(1);
          *(undefined4 *)(piVar3[*piVar3 + -0x14] + 0x70) = 0x80;
          piVar3[1] = 1;
        }
      }
      else if ((piVar3[1] != 0) && (iVar1 = *piVar3, iVar1 < 4)) {
        if (-1 < iVar1) {
          (**(code **)(*(int *)piVar3[iVar1 + -0x15] + 0x34))(1);
        }
        (**(code **)(*(int *)piVar3[*piVar3 + -0x14] + 0x34))(0);
        *(undefined4 *)(piVar3[*piVar3 + -0x14] + 0x70) = 0xff;
        piVar3[1] = 0;
      }
      iVar4 = iVar4 + 1;
      piVar3 = piVar3 + 0x18;
    } while (iVar4 < 4);
    iVar4 = *(int *)(param_1 + 0x224);
    if ((iVar4 != 4) && (iVar2 != iVar4)) {
      iVar2 = iVar4 * 0x60 + 0xa4 + param_1;
      if (*(int *)(iVar4 * 0x60 + 0x100 + param_1) != 0) {
        *(undefined4 *)(iVar2 + 0x5c) = 0;
        piVar3 = (int *)(*(int *)(iVar2 + 0x3c) + 0x20);
        *piVar3 = *piVar3 + -2;
        piVar3 = (int *)(*(int *)(iVar2 + 0x3c) + 0x24);
        *piVar3 = *piVar3 + -2;
      }
      *(undefined4 *)(param_1 + 0x224) = 4;
    }
  }
  return;
}

