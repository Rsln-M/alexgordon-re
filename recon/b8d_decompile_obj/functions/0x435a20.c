// rea decompile_all
// name: FUN_00435a20
// address: 0x435a20
// body: available
// range: 0x435a20-0x435d46 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00435a20(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  int in_ECX;
  float10 fVar17;
  float10 fVar18;
  
  iVar9 = *(int *)(*(int *)(in_ECX + 0x2c) + 8);
  if ((iVar9 != 0) && (*(int *)(in_ECX + 0x1e8) != 0)) {
    fVar3 = *(float *)(in_ECX + 0x1c);
    iVar10 = *(int *)(*(int *)(in_ECX + 0x2c) + 8);
    iVar1 = *(int *)(iVar10 + 0x24);
    iVar11 = *(int *)(in_ECX + 0x28);
    fVar4 = *(float *)(in_ECX + 500);
    fVar5 = *(float *)(in_ECX + 0x20);
    iVar10 = *(int *)(iVar10 + 0x28);
    fVar6 = *(float *)(in_ECX + 0x1f8);
    iVar2 = *(int *)(iVar9 + 0x24);
    uVar8 = *(ushort *)(in_ECX + 0x1ec);
    fVar17 = (float10)FUN_005deb4a();
    fVar7 = *(float *)(iVar11 + 0x1c0);
    fVar18 = (float10)FUN_005def00();
    fVar12 = (((float)fVar18 + 1.0) * (float)uVar8 + (1.0 - fVar7) * (float)fVar17) / (float)iVar2;
    iVar9 = *(int *)(iVar9 + 0x28);
    fVar17 = (float10)FUN_005deb4a();
    fVar7 = *(float *)(iVar11 + 0x1c4);
    fVar18 = (float10)FUN_005dedd0();
    fVar7 = (((float)fVar18 + 1.0) * (float)uVar8 + (1.0 - fVar7) * (float)fVar17) / (float)iVar9;
    fVar13 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    fVar14 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
    fVar15 = _DAT_0062f550 + _DAT_00628aac + (fVar13 - _DAT_0062f548 * *(float *)(iVar11 + 0x1c0));
    fVar16 = _DAT_0062f554 + _DAT_00628ab0 + (fVar14 - *(float *)(iVar11 + 0x1c4) * _DAT_0062f54c);
    fVar13 = _DAT_0062f550 +
             ((*(float *)(in_ECX + 0x1c) + fVar13) - *(float *)(iVar11 + 0x1c0) * _DAT_0062f548) +
             _DAT_00628aac;
    fVar14 = ((*(float *)(in_ECX + 0x20) + fVar14) - *(float *)(iVar11 + 0x1c4) * _DAT_0062f54c) +
             _DAT_00628ab0 + _DAT_0062f554;
    FUN_004d2860();
    FUN_004d2840();
    FUN_004af570(*(undefined1 *)(*(int *)(in_ECX + 0x2c) + 0x13f),
                 *(undefined1 *)(*(int *)(in_ECX + 0x2c) + 0x142));
    FUN_004d2810();
    FUN_004d48d0(*(undefined4 *)(*(int *)(in_ECX + 0x2c) + 8),fVar15,fVar16,fVar13 - fVar15,
                 fVar14 - fVar16,fVar12,fVar7,fVar12 + (fVar3 / (float)iVar1) * fVar4,
                 fVar7 + (fVar5 / (float)iVar10) * fVar6);
    FUN_004d2840();
    FUN_004d2860();
  }
  return;
}

