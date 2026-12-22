// rea decompile_all
// name: FUN_0045ae60
// address: 0x45ae60
// body: available
// range: 0x45ae60-0x45b1e6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0045ae60(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *unaff_EBX;
  char local_104 [256];
  uint local_4;
  
  local_4 = DAT_006245e0 ^ (uint)local_104;
  __snprintf(local_104,0x100,"glow%d",param_1);
  cVar1 = FUN_0048ffd0();
  if (cVar1 == '\0') {
    DAT_00665698 = cVar1;
    __security_check_cookie(local_4 ^ (uint)local_104);
    return;
  }
  if (DAT_00665698 != '\0') {
    iVar2 = FUN_0040e3f0(&DAT_00665698,0);
    *unaff_EBX = *(undefined4 *)(iVar2 + 0x84);
    __snprintf(local_104,0x100,"glow_rotate_period%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[1] = (_DAT_00665898 * 100) / 1000;
    __snprintf(local_104,0x100,"glow_r%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[2] = _DAT_00665898;
    __snprintf(local_104,0x100,"glow_g%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[3] = _DAT_00665898;
    __snprintf(local_104,0x100,"glow_b%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[4] = _DAT_00665898;
    __snprintf(local_104,0x100,"glow_a%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[5] = _DAT_00665898;
    __snprintf(local_104,0x100,"glow_delta_r%d",param_1);
    cVar1 = FUN_00490140("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_0066589c = 0;
    }
    uVar3 = FUN_005de530();
    unaff_EBX[6] = uVar3;
    __snprintf(local_104,0x100,"glow_delta_g%d",param_1);
    cVar1 = FUN_00490140("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_0066589c = 0;
    }
    uVar3 = FUN_005de530();
    unaff_EBX[7] = uVar3;
    __snprintf(local_104,0x100,"glow_delta_b%d",param_1);
    cVar1 = FUN_00490140("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_0066589c = 0;
    }
    uVar3 = FUN_005de530();
    unaff_EBX[8] = uVar3;
    __snprintf(local_104,0x100,"glow_delta_a%d",param_1);
    cVar1 = FUN_00490140("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_0066589c = 0;
    }
    uVar3 = FUN_005de530();
    unaff_EBX[9] = uVar3;
    __snprintf(local_104,0x100,"glow_color_period%d",param_1);
    cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_00665898 = 0;
    }
    unaff_EBX[10] = (_DAT_00665898 * 100) / 1000;
    __snprintf(local_104,0x100,"glow_size%d",param_1);
    cVar1 = FUN_00490140("data\\objects\\bonus\\bonus.ini");
    if (cVar1 == '\0') {
      _DAT_0066589c = 0;
    }
    unaff_EBX[0xb] = _DAT_0066589c;
  }
  __security_check_cookie(local_4 ^ (uint)local_104);
  return;
}

