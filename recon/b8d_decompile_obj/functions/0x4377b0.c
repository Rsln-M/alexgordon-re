// rea decompile_all
// name: FUN_004377b0
// address: 0x4377b0
// body: available
// range: 0x4377b0-0x437cb5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004377b0(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int in_ECX;
  float10 fVar9;
  float10 fVar10;
  float10 fVar11;
  
  FUN_00406380();
  iVar2 = *(int *)(in_ECX + 0x2c);
  if ((*(int *)(iVar2 + 8) != 0) && (*(int *)(iVar2 + 0xc) != 0)) {
    fVar4 = (*(float *)(in_ECX + 0x1c8) * *(float *)(in_ECX + 0x1c)) /
            (float)*(int *)(*(int *)(iVar2 + 0xc) + 0x24);
    fVar5 = (*(float *)(in_ECX + 0x1cc) * *(float *)(in_ECX + 0x20)) /
            (float)*(int *)(*(int *)(iVar2 + 0xc) + 0x28);
    fVar9 = (float10)FUN_005def00();
    fVar10 = (float10)FUN_005dedd0();
    if (ABS((float)fVar9) <= 0.001) {
      fVar6 = 0.0;
    }
    else {
      uVar1 = *(ushort *)(in_ECX + 0x1d0);
      fVar11 = (float10)FUN_005deb4a();
      fVar6 = ((float)fVar11 * (float)fVar9) / (float)uVar1;
    }
    if (ABS((float)fVar10) <= 0.001) {
      fVar7 = 0.0;
    }
    else {
      uVar1 = *(ushort *)(in_ECX + 0x1d0);
      fVar9 = (float10)FUN_005deb4a();
      fVar7 = ((float)fVar9 * (float)fVar10) / (float)uVar1;
    }
    iVar2 = *(int *)(*(int *)(in_ECX + 0x2c) + 8);
    uVar3 = *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0xc);
    if (iVar2 != 0) {
      if (*(float *)(in_ECX + 0x24) != 0.0) {
        fVar8 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
        FUN_00401740(fVar8);
        FUN_00401760(fVar8);
      }
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402ac0(iVar2,uVar1 & 0x80,uVar1 & 0x100,uVar1 & 0x10,uVar3,fVar4 + fVar6,fVar7 + fVar5,
                   fVar6 + fVar4 * 2.0,fVar7 + fVar5 * 2.0,0);
    }
  }
  return;
}

