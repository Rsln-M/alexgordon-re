// rea decompile_all
// name: FUN_0044aec0
// address: 0x44aec0
// body: available
// range: 0x44aec0-0x44b16c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044aec0(int param_1)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  int unaff_retaddr;
  float local_8;
  float local_4;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x2d8) + 0x29c);
  if (iVar2 == 2) {
    piVar1 = (int *)FUN_0040b040();
    piVar1[0x9e] = param_1;
    piVar1[10] = *(int *)(param_1 + 0x28);
    *(undefined2 *)(piVar1 + 0x9d) = 2;
    *(undefined2 *)(piVar1 + 0x86) = 0x66;
    *(undefined2 *)((int)piVar1 + 0x21a) = 0x62;
    iVar2 = FUN_0040e3f0("DATA\\OBJECTS\\OTHER\\arrow.tga",0);
    iVar2 = *(int *)(iVar2 + 0x84);
    piVar1[0x1f] = iVar2;
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 0x2c) = 1;
    }
    *(undefined2 *)((int)piVar1 + 0x1e2) = 0x19;
    piVar1[0x8b] = 0;
    piVar1[0x8c] = 0;
    piVar1[0xa9] = param_1;
    piVar1[0x74] = (int)((float)*(int *)(param_1 + 0x2b4) * 10.0);
    piVar1[0x75] = 0;
    local_8 = *(float *)(param_1 + 0x1c0) + *(float *)(param_1 + 0xc);
    if (*(int *)(param_1 + 0x2b4) < 1) {
      local_4 = *(float *)(param_1 + 0x1cc) * 0.4 +
                *(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10);
      (**(code **)(*piVar1 + 0x78))(&local_8);
    }
    else {
      local_8 = local_8 + *(float *)(param_1 + 0x1c8);
      local_4 = *(float *)(param_1 + 0x1cc) * 0.4 +
                *(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10);
      (**(code **)(*piVar1 + 0x78))(&local_8);
      if ((*(byte *)(piVar1[0xb] + 6) & 0x80) == 0) {
        *(byte *)(piVar1 + 0x7f) = *(byte *)(piVar1 + 0x7f) | 8;
        *(ushort *)(piVar1[0xb] + 6) = *(ushort *)(piVar1[0xb] + 6) | 0x80;
        FUN_004015e0(piVar1 + 0x70,piVar1 + 0x72,(char)piVar1[0x85]);
        param_1 = unaff_retaddr;
      }
    }
    local_8 = 1.0;
    FUN_0043e3b0();
  }
  else {
    if (iVar2 != 1) {
      return;
    }
    piVar1 = (int *)FUN_0040b040();
    piVar1[0xd8] = param_1;
    piVar1[10] = *(int *)(param_1 + 0x28);
    iVar2 = FUN_0040e3f0("DATA\\DESIGN4\\stone1.tga",0);
    iVar2 = *(int *)(iVar2 + 0x84);
    piVar1[0x1f] = iVar2;
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 0x2c) = 1;
    }
    local_8 = 0.0;
    local_4 = 0.0;
    *(undefined2 *)((int)piVar1 + 0x1e2) = 0x19;
    FUN_00476030();
    piVar1[0x74] = (int)((float)*(int *)(param_1 + 0x2b4) * 5.0);
    piVar1[0x75] = -0x3f200000;
    local_8 = *(float *)(param_1 + 0x1c0) + *(float *)(param_1 + 0xc);
    if (*(int *)(param_1 + 0x2b4) < 1) {
      pcVar3 = *(code **)(*piVar1 + 0x78);
    }
    else {
      local_8 = local_8 + *(float *)(param_1 + 0x1c8);
      pcVar3 = *(code **)(*piVar1 + 0x78);
    }
    local_4 = *(float *)(param_1 + 0x1cc) * 0.5 +
              *(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10);
    (*pcVar3)(&local_8);
    local_8 = 1.0;
    FUN_004781d0();
  }
  FUN_004086f0(*(int *)(param_1 + 0x2d8) + 0x2c5,0x3f800000);
  return;
}

