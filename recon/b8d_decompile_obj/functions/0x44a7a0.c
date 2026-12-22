// rea decompile_all
// name: FUN_0044a7a0
// address: 0x44a7a0
// body: available
// range: 0x44a7a0-0x44a99d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a7a0(void)

{
  float fVar1;
  int iVar2;
  undefined1 uVar3;
  int iVar4;
  int in_ECX;
  undefined4 uVar5;
  undefined4 uVar6;
  
  *(undefined4 *)(in_ECX + 0xc) = *(undefined4 *)(in_ECX + 0x1d8);
  *(undefined4 *)(in_ECX + 0x10) = *(undefined4 *)(in_ECX + 0x1dc);
  *(undefined1 *)(in_ECX + 0x233) = 0;
  *(undefined1 *)(in_ECX + 0x234) = 1;
  *(undefined1 *)(in_ECX + 0x235) = 0;
  *(undefined1 *)(in_ECX + 0x236) = 0;
  *(undefined1 *)(in_ECX + 0x237) = 0;
  if (((*(float *)(*(int *)(in_ECX + 0x2d8) + 0x298) <= 0.0) ||
      (*(int *)(*(int *)(in_ECX + 0x2d8) + 0x208) == 0)) || (*(int *)(in_ECX + 0x22c) != 0)) {
    uVar6 = 1;
    uVar5 = 0;
    FUN_0044a710(0,1);
    FUN_0040e840(in_ECX,uVar5,uVar6);
    *(undefined4 *)(in_ECX + 0x250) = 3;
  }
  else {
    FUN_0040e840(in_ECX,1,1);
    *(undefined4 *)(in_ECX + 0x250) = 0;
  }
  *(undefined2 *)(in_ECX + 0x218) = 0x72;
  *(undefined2 *)(in_ECX + 0x21a) = 0x72;
  *(undefined4 *)(in_ECX + 0x2b0) = 0;
  *(undefined2 *)(in_ECX + 0x6c) = 4;
  if (*(short *)(in_ECX + 0x228) < 1) {
    *(undefined4 *)(in_ECX + 0x2b4) = 0xffffffff;
    FUN_004100c0(0);
    *(undefined4 *)(in_ECX + 0x2c8) = 1;
    *(float *)(in_ECX + 700) = (float)(int)*(short *)(in_ECX + 0x228) + *(float *)(in_ECX + 0x1d8);
    fVar1 = *(float *)(in_ECX + 0x1d8);
  }
  else {
    *(undefined4 *)(in_ECX + 0x2b4) = 1;
    FUN_004100c0(1);
    *(undefined4 *)(in_ECX + 700) = *(undefined4 *)(in_ECX + 0x1d8);
    *(undefined4 *)(in_ECX + 0x2c8) = 0;
    fVar1 = (float)(int)*(short *)(in_ECX + 0x228) + *(float *)(in_ECX + 0x1d8);
  }
  *(float *)(in_ECX + 0x2c0) = fVar1;
  if (*(char *)(in_ECX + 0x2b9) != '\0') {
    iVar2 = *(int *)(in_ECX + 0x2b4);
    iVar4 = -iVar2;
    if ((iVar4 != 0) && (iVar2 != iVar4)) {
      *(int *)(in_ECX + 0x2b4) = iVar4;
      FUN_004100c0(iVar2 != 0 && -1 < iVar4);
    }
    *(uint *)(in_ECX + 0x2c8) = (uint)(*(int *)(in_ECX + 0x2c8) != 1);
  }
  *(undefined4 *)(in_ECX + 0x1d4) = 0;
  *(undefined4 *)(in_ECX + 0x1d0) = 0;
  FUN_0043a8e0();
  if ((*(char *)(*(int *)(in_ECX + 0x2d8) + 0x288) == '\0') &&
     (((*(char *)(*(int *)(in_ECX + 0x2d8) + 0x289) == '\0' || (*(int *)(in_ECX + 0x250) < 8)) ||
      (0xc < *(int *)(in_ECX + 0x250))))) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  *(undefined1 *)(in_ECX + 0x2cc) = 0;
  *(undefined1 *)(in_ECX + 0x2c4) = 0;
  *(undefined4 *)(in_ECX + 0x2d0) = 0;
  *(undefined1 *)(in_ECX + 0x233) = uVar3;
  *(bool *)(in_ECX + 0x2b8) = *(int *)(in_ECX + 0x22c) != 0;
  return;
}

