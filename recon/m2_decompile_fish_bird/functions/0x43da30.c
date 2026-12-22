// rea decompile_all
// name: FUN_0043da30
// address: 0x43da30
// body: available
// range: 0x43da30-0x43dbb2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043da30(void)

{
  char *pcVar1;
  int *piVar2;
  int iVar3;
  int unaff_EBX;
  float local_c;
  float local_8;
  
  *(undefined1 *)(unaff_EBX + 0x255) = 0;
  piVar2 = (int *)FUN_0040b040();
  piVar2[0x9e] = unaff_EBX;
  piVar2[10] = *(int *)(unaff_EBX + 0x28);
  *(undefined2 *)(piVar2 + 0x9d) = 2;
  *(undefined2 *)(piVar2 + 0x86) = 0x66;
  *(undefined2 *)((int)piVar2 + 0x21a) = 0x62;
  pcVar1 = *(char **)(*(int *)(unaff_EBX + 0x270) + 0xa4);
  if (*pcVar1 != '\0') {
    iVar3 = FUN_0040e3f0(pcVar1,0);
    iVar3 = *(int *)(iVar3 + 0x84);
    piVar2[0x1f] = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x2c) = 1;
    }
  }
  *(undefined2 *)((int)piVar2 + 0x1e2) = 0;
  piVar2[0x8b] = 0;
  piVar2[0x8c] = 0x3e99999a;
  piVar2[0x8d] = 0x3f7ae148;
  piVar2[0x8e] = 0x3f7ae148;
  piVar2[0x8f] = 0x3f800000;
  piVar2[0x90] = 0x3f800000;
  piVar2[0xa9] = unaff_EBX;
  piVar2[0x74] = *(int *)(unaff_EBX + 0x1d0);
  piVar2[0x75] = *(int *)(unaff_EBX + 0x1d4);
  iVar3 = FUN_004d4da0();
  local_8 = *(float *)(unaff_EBX + 0x1c4) + *(float *)(unaff_EBX + 0x10) +
            *(float *)(unaff_EBX + 0x1cc) + (float)iVar3 * 0.5;
  local_c = *(float *)(unaff_EBX + 0x1c0) + *(float *)(unaff_EBX + 0xc) +
            *(float *)(unaff_EBX + 0x1c8) * 0.5;
  (**(code **)(*piVar2 + 0x78))(&local_c);
  local_c = 1.0;
  FUN_0043e3b0();
  *(undefined1 *)((int)piVar2 + 0x2b1) = 4;
  FUN_0043e130();
  FUN_004086f0(*(int *)(unaff_EBX + 0x270) + 200,0x3f800000);
  return;
}

