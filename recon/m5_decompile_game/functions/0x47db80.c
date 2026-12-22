// rea decompile_all
// name: FUN_0047db80
// address: 0x47db80
// body: available
// range: 0x47db80-0x47dc5a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047db80(void)

{
  short sVar1;
  int in_EAX;
  undefined4 uVar2;
  int *in_ECX;
  byte *pbVar3;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  
  local_50 = (*(float *)(in_EAX + 0xc) - *(float *)(*(int *)(in_EAX + 0x28) + 0x1c0) * _DAT_0062f548
             ) + _DAT_00628aac + _DAT_0062f550;
  sVar1 = *(short *)(*(int *)(in_EAX + 0x2c) + 4);
  local_4c = (*(float *)(in_EAX + 0x10) -
             *(float *)(*(int *)(in_EAX + 0x28) + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
             _DAT_0062f554;
  if (sVar1 == 0x44f) {
    pbVar3 = *(byte **)(in_EAX + 0x238);
  }
  else {
    if (sVar1 != 0x45e) {
      return;
    }
    pbVar3 = *(byte **)(in_EAX + 0x248);
  }
  local_48 = (float)*in_ECX;
  local_44 = (float)in_ECX[1];
  uVar2 = FUN_0047e7b0(pbVar3 + 0x84,*(int *)(in_EAX + 0x1f0) >> 10,*(int *)(in_EAX + 0x2c) + 0x13f,
                       *(int *)(in_EAX + 0x2c) + 0x143,&local_50,1 < *pbVar3);
  FUN_0042c690(uVar2);
  return;
}

