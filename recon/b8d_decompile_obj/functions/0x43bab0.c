// rea decompile_all
// name: FUN_0043bab0
// address: 0x43bab0
// body: available
// range: 0x43bab0-0x43bc6b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bab0(void)

{
  float fVar1;
  short sVar2;
  char cVar3;
  uint3 uVar5;
  int iVar4;
  uint uVar6;
  int *unaff_ESI;
  float10 fVar7;
  float local_10 [3];
  
  if ((float)unaff_ESI[0x96] <= 0.0) {
    iVar4 = unaff_ESI[0x9c];
    unaff_ESI[3] = (int)(*(float *)(unaff_ESI[0x1c] + 0x110) - (float)unaff_ESI[5]);
    fVar1 = -*(float *)(iVar4 + 0x98);
  }
  else {
    iVar4 = unaff_ESI[0x1c];
    unaff_ESI[3] = (int)(*(float *)(iVar4 + 0x108) - ((float)unaff_ESI[7] + (float)unaff_ESI[5]));
    fVar1 = *(float *)(unaff_ESI[0x9c] + 0x98);
  }
  unaff_ESI[0x74] = (int)fVar1;
  unaff_ESI[0x75] = 0;
  fVar1 = (float)unaff_ESI[0x96];
  uVar5 = (uint3)(CONCAT22((short)((uint)iVar4 >> 0x10),
                           (ushort)(0.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                           (ushort)(fVar1 == 0.0) << 0xe) >> 8);
  if (0.0 < fVar1) {
    iVar4 = CONCAT31(uVar5,1);
  }
  else {
    iVar4 = (uint)uVar5 << 8;
  }
  FUN_004100c0(iVar4);
  sVar2 = *(short *)((int)unaff_ESI + 0x22a);
  *(undefined1 *)(unaff_ESI + 0x95) = 1;
  unaff_ESI[0x99] = 0;
  if (sVar2 < 0) {
    unaff_ESI[0x98] = (uint)*(ushort *)(unaff_ESI + 0x97) + unaff_ESI[0x8b];
  }
  else {
    unaff_ESI[0x98] = unaff_ESI[0x8b];
  }
  if (*(ushort *)(unaff_ESI + 0x97) != 0) {
    fVar1 = (float)unaff_ESI[0x98];
    if (unaff_ESI[0x98] < 0) {
      fVar1 = fVar1 + 4.2949673e+09;
    }
    local_10[0] = (fVar1 * 3.1415927) / (float)*(ushort *)(unaff_ESI + 0x97);
    fVar7 = (float10)FUN_005dedd0();
    uVar6 = (int)sVar2 >> 0x1f;
    local_10[0] = (float)(((int)sVar2 ^ uVar6) - uVar6);
    unaff_ESI[4] = (int)((float)fVar7 * (float)(int)local_10[0] + (float)unaff_ESI[0x77]);
  }
  if ((*(int *)(unaff_ESI[0x9c] + 0xa4) == 0) || (*(int *)(unaff_ESI[0x9c] + 100) == 0)) {
    cVar3 = '\0';
  }
  else {
    cVar3 = '\x01';
  }
  *(char *)((int)unaff_ESI + 0x255) = cVar3;
  if (cVar3 == '\0') {
    unaff_ESI[0x94] = 1;
  }
  else {
    unaff_ESI[0x94] = 0;
  }
  FUN_0040e840(unaff_ESI,1,1);
  (**(code **)(*unaff_ESI + 0x70))(local_10);
  local_10[0] = local_10[0] - *(float *)(unaff_ESI[0x1c] + 0x11c);
  FUN_00496cd0(0x3f800000);
  return;
}

