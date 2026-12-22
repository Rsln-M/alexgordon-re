// rea decompile_all
// name: FUN_0043bd50
// address: 0x43bd50
// body: available
// range: 0x43bd50-0x43c1c0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bd50(void)

{
  ushort uVar1;
  float fVar2;
  char cVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  float10 fVar6;
  float local_18;
  float local_10;
  
  FUN_00441410();
  if (*(int *)(in_ECX + 0x250) == 2) {
    cVar3 = FUN_00406230();
    iVar4 = DAT_0062f224;
    if (cVar3 == '\0') {
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      if ((*(int *)(iVar4 + 0x4b4) != 0) && (*(int **)(in_ECX + 0x26c) != (int *)0x0)) {
        (**(code **)(**(int **)(in_ECX + 0x26c) + 4))();
        *(undefined4 *)(in_ECX + 0x26c) = 0;
      }
    }
    else {
      *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x1d0) * 0.98;
      *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x1d4) + 0.01;
    }
    goto LAB_0043c1a6;
  }
  *(int *)(in_ECX + 0x264) = *(int *)(in_ECX + 0x264) + 10;
  if (*(char *)(in_ECX + 0x254) == '\0') {
    if ((*(ushort *)(in_ECX + 0x25e) != 0) &&
       ((uint)*(ushort *)(in_ECX + 0x25e) < *(uint *)(in_ECX + 0x264))) {
      FUN_0043bab0();
    }
    goto LAB_0043c1a6;
  }
  cVar3 = *(char *)(in_ECX + 0x236);
  if ((cVar3 == '\0') && (*(char *)(in_ECX + 0x237) == '\0')) {
    FUN_0040e840(in_ECX,1,0);
    uVar1 = *(ushort *)(in_ECX + 0x25c);
    if (uVar1 != 0) {
      iVar4 = *(int *)(in_ECX + 0x260);
      fVar2 = (float)iVar4;
      if (iVar4 < 0) {
        fVar2 = fVar2 + 4.2949673e+09;
      }
      fVar6 = (float10)FUN_00401760((fVar2 * 3.1415927) / (float)uVar1);
      uVar5 = (int)*(short *)(in_ECX + 0x22a) >> 0x1f;
      *(float *)(in_ECX + 0x1d4) =
           (float)(fVar6 * (float10)(int)(((int)*(short *)(in_ECX + 0x22a) ^ uVar5) - uVar5) +
                  (float10)*(float *)(in_ECX + 0x1dc)) - *(float *)(in_ECX + 0x10);
      *(uint *)(in_ECX + 0x260) = (iVar4 + 10U) % ((uint)uVar1 * 2);
    }
    FUN_0041fa00(*(float *)(*(int *)(in_ECX + 0x270) + 0x9c) * *(float *)(in_ECX + 600),
                 *(undefined4 *)(*(int *)(in_ECX + 0x270) + 0x98));
    if ((*(char *)(in_ECX + 0x255) != '\0') && (cVar3 = FUN_0043d950(), cVar3 != '\0')) {
      FUN_0043da30();
      FUN_0043dc40();
    }
    cVar3 = FUN_0043bd00();
    if (cVar3 != '\0') {
      *(undefined1 *)(in_ECX + 0x254) = 0;
      *(undefined4 *)(in_ECX + 0x264) = 0;
      FUN_00496eb0();
    }
    goto LAB_0043c1a6;
  }
  *(float *)(in_ECX + 0x1d0) =
       *(float *)(*(int *)(in_ECX + 0x270) + 0xa0) * *(float *)(in_ECX + 0x1d0);
  if (*(short *)(in_ECX + 0x25c) == 0) goto LAB_0043c1a6;
  fVar6 = (float10)FUN_005dedd0();
  uVar5 = (int)*(short *)(in_ECX + 0x22a) >> 0x1f;
  *(float *)(in_ECX + 0x1d4) =
       ((float)fVar6 * (float)(int)(((int)*(short *)(in_ECX + 0x22a) ^ uVar5) - uVar5) +
       *(float *)(in_ECX + 0x1dc)) - *(float *)(in_ECX + 0x10);
  local_18 = 0.0;
  local_10 = 0.0;
  if (cVar3 != '\0') {
    iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x50))();
    if (10000U - iVar4 < 500) {
      iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x50))();
      iVar4 = iVar4 + -0x251c;
    }
    else {
      uVar5 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x50))();
      if (499 < uVar5) goto LAB_0043c004;
      iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x50))();
      iVar4 = 500 - iVar4;
    }
    local_18 = (float)iVar4;
    if (iVar4 < 0) {
      local_18 = local_18 + 4.2949673e+09;
    }
    local_18 = local_18 / 500.0;
  }
LAB_0043c004:
  if (*(char *)(in_ECX + 0x237) != '\0') {
    iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x54))();
    if (10000U - iVar4 < 500) {
      iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x54))();
      iVar4 = iVar4 + -0x251c;
    }
    else {
      uVar5 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x54))();
      if (499 < uVar5) goto LAB_0043c09b;
      iVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x54))();
      iVar4 = 500 - iVar4;
    }
    local_10 = (float)iVar4;
    if (iVar4 < 0) {
      local_10 = local_10 + 4.2949673e+09;
    }
    local_10 = local_10 / 500.0;
  }
LAB_0043c09b:
  if (local_18 <= local_10) {
    local_18 = local_10;
  }
  *(uint *)(in_ECX + 0x260) =
       (uint)(*(int *)(in_ECX + 0x260) + (int)ROUND(local_18 * 10.0)) %
       ((uint)*(ushort *)(in_ECX + 0x25c) * 2);
LAB_0043c1a6:
  FUN_00408640(in_ECX + 0x268,0x3f800000);
  return;
}

