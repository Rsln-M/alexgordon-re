// rea decompile_all
// name: FUN_0045b1f0
// address: 0x45b1f0
// body: available
// range: 0x45b1f0-0x45b362 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b1f0(undefined4 param_1,int param_2,undefined4 param_3)

{
  float fVar1;
  int in_EAX;
  undefined4 uVar2;
  int *unaff_ESI;
  float10 fVar3;
  float *pfVar4;
  float local_24;
  float local_20;
  float local_1c;
  int local_18;
  int local_14;
  float local_10;
  float local_c;
  
  if (*unaff_ESI != 0) {
    local_20 = (float)in_EAX;
    if (in_EAX < 0) {
      local_20 = local_20 + 4.2949673e+09;
    }
    local_24 = local_20 * 3.1415927 * 0.5 + ((float)param_2 * 3.1415927) / (float)unaff_ESI[10];
    fVar3 = (float10)FUN_005def00();
    local_24 = 0.0;
    fVar1 = (float)fVar3 * 0.5 + 0.5;
    local_18 = unaff_ESI[0xb];
    pfVar4 = &local_24;
    local_14 = unaff_ESI[0xb];
    local_1c = -(float)unaff_ESI[0xb] * 0.5;
    local_10 = local_1c;
    local_c = local_1c;
    uVar2 = FUN_00403e50((int)ROUND((float)unaff_ESI[8] * fVar1 + (float)unaff_ESI[4]),
                         (int)ROUND((float)unaff_ESI[9] * fVar1 + (float)unaff_ESI[5]));
    local_1c = local_20 * 180.0 * 0.5 + (float)((param_2 * 0x168) / unaff_ESI[1]);
    FUN_004035a0(param_1,local_1c,param_3,uVar2,pfVar4);
  }
  return;
}

