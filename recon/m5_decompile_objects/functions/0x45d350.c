// rea decompile_all
// name: FUN_0045d350
// address: 0x45d350
// body: available
// range: 0x45d350-0x45d388 inclusive
// range: 0x45d390-0x45d4e6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d350(undefined4 param_1,undefined4 param_2,float *param_3,float *param_4,int param_5,
                 int param_6)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  byte in_AL;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  float10 fVar10;
  uint local_24;
  float local_10;
  float local_c;
  
  if (in_AL != 0) {
    local_24 = (uint)in_AL;
    do {
      iVar5 = FUN_0045d210();
      if (iVar5 < 0x13) {
        piVar6 = (int *)FUN_0040b040();
        iVar7 = DAT_00628aec * 0x343fd + 0x269ec3;
        fVar1 = *param_4;
        DAT_00628aec = iVar7;
        fVar9 = (float10)FUN_005def00();
        iVar8 = iVar7 * 0x343fd + 0x269ec3;
        fVar2 = *param_3;
        fVar3 = param_4[1];
        DAT_00628aec = iVar8;
        fVar10 = (float10)FUN_005dedd0();
        fVar4 = param_3[1];
        piVar6[10] = param_6;
        local_c = -(((float)(iVar8 >> 0x10 & 0x7fff) * fVar3 * 3.0517578e-05 + fVar4) *
                   (float)fVar10);
        local_10 = ((float)(iVar7 >> 0x10 & 0x7fff) * fVar1 * 3.0517578e-05 + fVar2) * (float)fVar9;
        FUN_0045d0c0(iVar5,&local_10);
        (**(code **)(*piVar6 + 0x78))(param_1);
        piVar6[0x93] = param_5;
        *(undefined1 *)(piVar6 + 0x94) = 1;
        if ((iVar5 == 0xc) || (iVar5 == 0xd)) {
          piVar6[0x95] = 0;
          piVar6[0x96] = 0;
        }
      }
      local_24 = local_24 - 1;
    } while (local_24 != 0);
  }
  return;
}

