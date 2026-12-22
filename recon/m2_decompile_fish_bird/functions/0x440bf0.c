// rea decompile_all
// name: FUN_00440bf0
// address: 0x440bf0
// body: available
// range: 0x440bf0-0x4410b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00440bf0(int *param_1)

{
  float fVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int iVar4;
  byte bVar5;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float local_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  undefined4 local_10;
  undefined4 local_c;
  
  if ((char)in_ECX[0x8d] == '\0') {
    return 0;
  }
  if (*(char *)((int)in_ECX + 0x236) != '\0') {
    local_10 = 0;
    local_c = 0;
    (**(code **)(*in_ECX + 0x94))(0xbf800000,param_1,&local_10,1);
    return 0;
  }
  if (*(short *)(param_1[0xb] + 4) != 0x3e9) {
    return 0;
  }
  (**(code **)(*param_1 + 0x60))(&local_28);
  (**(code **)(*param_1 + 0x68))(&fStack_24,&fStack_1c);
  cVar2 = (**(code **)(*in_ECX + 0xac))();
  if ((cVar2 == '\0') || (*(char *)((int)param_1 + 0x552) == '\0')) {
    fStack_20 = fStack_30 + local_28 + fStack_20;
    if ((float)in_ECX[0x73] * 0.8 + (float)in_ECX[0x71] + (float)in_ECX[4] <= fStack_20) {
      if (*(char *)((int)in_ECX + 0x235) != '\0') {
        return 0;
      }
    }
    else if ((*(char *)((int)in_ECX + 0x233) == '\0') || (*(char *)((int)in_ECX + 0x235) != '\0')) {
      fStack_1c = 0.0;
      fStack_18 = 0.0;
      (**(code **)(*in_ECX + 0x94))(0xbf800000,param_1,&fStack_1c,1);
      FUN_004086f0("HERO_MONSTER",0x3f800000);
      local_28 = -*(float *)(in_ECX[0x92] + 0x24);
      FUN_0041bed0();
      return 1;
    }
    if ((float)in_ECX[0x73] * 0.5 + (float)in_ECX[0x71] + (float)in_ECX[4] <= fStack_20) {
      fStack_18 = *(float *)(in_ECX[0x92] + 0x30);
    }
    else {
      fStack_18 = -*(float *)(in_ECX[0x92] + 0x30);
    }
    fVar1 = (fStack_34 + fStack_2c + fStack_24 * 0.5) -
            ((float)in_ECX[0x72] * 0.5 + (float)in_ECX[0x70] + (float)in_ECX[3]);
    if (fVar1 == 0.0) {
      iVar4 = 0;
    }
    else if (fVar1 <= 0.0) {
      iVar4 = -1;
    }
    else {
      iVar4 = 1;
    }
    iVar3 = in_ECX[0x92];
    fStack_1c = *(float *)(iVar3 + 0x2c) * (float)iVar4;
    goto LAB_00440ec1;
  }
  if ((char)param_1[0x7a] == '\v') {
    fVar1 = ((float)in_ECX[0x72] * 0.5 + (float)in_ECX[0x70] + (float)in_ECX[3]) -
            (fStack_34 + fStack_2c + fStack_24 * 0.5);
    if (fVar1 == 0.0) {
      iVar4 = 0;
    }
    else if (fVar1 <= 0.0) {
      iVar4 = -1;
    }
    else {
      iVar4 = 1;
    }
    if ((float)param_1[0x74] == 0.0) goto LAB_00440dac;
    bVar5 = 0.0 < (float)param_1[0x74] |
            (byte)((ushort)((ushort)NAN((float)param_1[0x74]) << 10) >> 8);
LAB_00440d99:
    if ((POPCOUNT(bVar5) & 1U) == 0) {
      iVar3 = -1;
    }
    else {
      iVar3 = 1;
    }
  }
  else {
    fVar1 = ((float)in_ECX[0x71] + (float)in_ECX[4] + (float)in_ECX[0x73] * 0.5) -
            (fStack_20 * 0.5 + local_28 + fStack_30);
    if (fVar1 == 0.0) {
      iVar4 = 0;
    }
    else if (fVar1 <= 0.0) {
      iVar4 = -1;
    }
    else {
      iVar4 = 1;
    }
    if ((float)param_1[0x75] != 0.0) {
      bVar5 = 0.0 < (float)param_1[0x75] |
              (byte)((ushort)((ushort)NAN((float)param_1[0x75]) << 10) >> 8);
      goto LAB_00440d99;
    }
LAB_00440dac:
    iVar3 = 0;
  }
  if ((100U - param_1[0x3b0] < 0x32) &&
     (((*(char *)((int)in_ECX + 0x233) == '\0' || (*(char *)((int)in_ECX + 0x235) != '\0')) &&
      (iVar4 == iVar3)))) {
    fStack_1c = 0.0;
    fStack_18 = 0.0;
    (**(code **)(*in_ECX + 0x94))(0xbf800000,param_1,&fStack_1c,1);
    FUN_0041f840();
    FUN_004086f0("HERO_MONSTER",0x3f800000);
    return 1;
  }
  if (*(char *)((int)in_ECX + 0x235) != '\0') {
    return 0;
  }
  FUN_0041f840();
  iVar3 = in_ECX[0x92];
LAB_00440ec1:
  (**(code **)(*param_1 + 0x94))(-*(float *)(iVar3 + 0x20));
  (**(code **)(*in_ECX + 0xb0))();
  return 2;
}

