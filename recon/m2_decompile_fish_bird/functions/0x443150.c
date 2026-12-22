// rea decompile_all
// name: FUN_00443150
// address: 0x443150
// body: available
// range: 0x443150-0x44340d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00443150(void)

{
  float fVar1;
  short sVar2;
  undefined1 uVar3;
  int iVar4;
  uint3 uVar5;
  int *in_ECX;
  uint uVar6;
  float10 fVar7;
  float local_10 [3];
  
  in_ECX[3] = in_ECX[0x76];
  in_ECX[4] = in_ECX[0x77];
  *(undefined1 *)((int)in_ECX + 0x233) = 0;
  *(undefined1 *)(in_ECX + 0x8d) = 1;
  *(undefined1 *)((int)in_ECX + 0x235) = 0;
  *(undefined1 *)((int)in_ECX + 0x236) = 0;
  *(undefined1 *)((int)in_ECX + 0x237) = 0;
  if (in_ECX[0x8b] == 0) {
    if (((short)in_ECX[0x8a] == 0) || (*(int *)(in_ECX[0xa1] + 100) == 0)) {
      in_ECX[0x97] = 0;
      in_ECX[0x96] = 1;
    }
    else {
      in_ECX[0x96] = 4;
    }
    FUN_0040e840(in_ECX,1,1);
  }
  else {
    in_ECX[0x96] = 3;
    FUN_0040e840(in_ECX,1,1);
    in_ECX[0x96] = 2;
  }
  iVar4 = in_ECX[0xa1];
  in_ECX[0x97] = 0;
  *(undefined2 *)(in_ECX + 0x1b) = 4;
  *(undefined2 *)(in_ECX + 0x86) = 0x400;
  *(undefined2 *)((int)in_ECX + 0x21a) = 0;
  if (*(char *)(iVar4 + 0x196) != '\0') {
    *(undefined2 *)(in_ECX + 0x86) = 0x460;
    *(undefined2 *)((int)in_ECX + 0x21a) = 0x60;
  }
  if ((*(char *)(iVar4 + 0x194) == '\0') &&
     ((*(char *)(iVar4 + 0x195) == '\0' || ((in_ECX[0x96] != 5 && (in_ECX[0x96] != 6)))))) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  *(undefined1 *)((int)in_ECX + 0x233) = uVar3;
  sVar2 = (short)in_ECX[0x8a];
  iVar4 = 0;
  if (sVar2 < 0) {
    in_ECX[0x9a] = -0x40800000;
    in_ECX[0x98] = (int)((float)(int)sVar2 + (float)in_ECX[0x76]);
    fVar1 = (float)in_ECX[0x76];
  }
  else {
    iVar4 = (int)sVar2;
    in_ECX[0x9a] = 0x3f800000;
    in_ECX[0x98] = in_ECX[0x76];
    fVar1 = (float)iVar4 + (float)in_ECX[0x76];
  }
  local_10[0] = (float)(int)sVar2;
  in_ECX[0x99] = (int)fVar1;
  fVar1 = (float)in_ECX[0x9a];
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
  sVar2 = *(short *)((int)in_ECX + 0x22a);
  in_ECX[0x74] = 0;
  in_ECX[0x75] = 0;
  in_ECX[0x9d] = 0;
  *(undefined1 *)((int)in_ECX + 0x26d) = 0;
  if (sVar2 < 0) {
    in_ECX[0x9c] = (uint)*(ushort *)(in_ECX + 0x94) + in_ECX[0x8b];
  }
  else {
    in_ECX[0x9c] = in_ECX[0x8b];
  }
  if (*(ushort *)(in_ECX + 0x94) != 0) {
    fVar1 = (float)in_ECX[0x9c];
    if (in_ECX[0x9c] < 0) {
      fVar1 = fVar1 + 4.2949673e+09;
    }
    local_10[0] = (fVar1 * 3.1415927) / (float)*(ushort *)(in_ECX + 0x94);
    fVar7 = (float10)FUN_005dedd0();
    uVar6 = (int)sVar2 >> 0x1f;
    local_10[0] = (float)(((int)sVar2 ^ uVar6) - uVar6);
    in_ECX[4] = (int)((float)fVar7 * (float)(int)local_10[0] + (float)in_ECX[0x77]);
  }
  in_ECX[0x9e] = 0;
  (**(code **)(*in_ECX + 0x70))(local_10);
  local_10[0] = local_10[0] - *(float *)(in_ECX[0x1c] + 0x11c);
  FUN_00496cd0(0x3f800000);
  return;
}

