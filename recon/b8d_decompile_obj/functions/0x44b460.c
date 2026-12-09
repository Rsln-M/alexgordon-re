// rea decompile_all
// name: FUN_0044b460
// address: 0x44b460
// body: available
// range: 0x44b460-0x44b57d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044b460(void)

{
  float fVar1;
  char cVar2;
  int in_EAX;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  if (*(int *)(in_EAX + 0x2c8) == 0) {
    fVar1 = *(float *)(in_EAX + 700) - *(float *)(in_EAX + 0xc);
  }
  else {
    fVar1 = *(float *)(in_EAX + 0xc) - *(float *)(in_EAX + 0x2c0);
  }
  if (fVar1 <= 0.0) {
    if (*(int *)(in_EAX + 0x250) == 5) {
      uVar4 = *(undefined4 *)(*(int *)(in_EAX + 0x2d8) + 0x254);
    }
    else {
      uVar4 = *(undefined4 *)(*(int *)(in_EAX + 0x2d8) + 0x244);
    }
    cVar2 = FUN_00441380((float)*(int *)(in_EAX + 0x2b4),uVar4);
    if (cVar2 == '\0') {
      iVar3 = *(int *)(in_EAX + 0x2d8);
      *(float *)(in_EAX + 0x1d0) = *(float *)(iVar3 + 0x248) * *(float *)(in_EAX + 0x1d0);
      FUN_0041fa00(*(float *)(iVar3 + 0x240) * (float)*(int *)(in_EAX + 0x2b4),
                   *(undefined4 *)(iVar3 + 0x244));
      FUN_00496fe0();
      return;
    }
  }
  iVar3 = -*(int *)(in_EAX + 0x2b4);
  if ((iVar3 != 0) && (*(int *)(in_EAX + 0x2b4) != iVar3)) {
    *(int *)(in_EAX + 0x2b4) = iVar3;
    FUN_004100c0(0 < iVar3);
  }
  uVar5 = 0;
  uVar4 = 1;
  *(undefined4 *)(in_EAX + 0x250) = 3;
  FUN_0044a710(1,0);
  FUN_0040e840(in_EAX,uVar4,uVar5);
  *(undefined4 *)(in_EAX + 0x2b0) = 0;
  *(undefined1 *)(in_EAX + 0x2cc) = 1;
  return;
}

