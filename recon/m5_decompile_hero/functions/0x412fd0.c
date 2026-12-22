// rea decompile_all
// name: FUN_00412fd0
// address: 0x412fd0
// body: available
// range: 0x412fd0-0x4131c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00412fd0(void)

{
  int iVar1;
  char cVar2;
  int *in_ECX;
  float local_10;
  float local_c;
  
  in_ECX[3] = (int)((float)in_ECX[0x74] + (float)in_ECX[3]);
  in_ECX[4] = (int)((float)in_ECX[0x75] + (float)in_ECX[4]);
  if (in_ECX[0x3c9] != 0) {
    local_10 = 0.0;
    local_c = 0.0;
    (**(code **)(*in_ECX + 0x94))(in_ECX[0x3c8],in_ECX[0x3c9],&local_10,1);
    in_ECX[0x3c9] = 0;
  }
  if (((in_ECX[0x3bd] != 0) && (*(char *)((int)in_ECX + 0x54d) == '\0')) &&
     ((char)in_ECX[0x3bc] != '\0')) {
    if (*(short *)(*(int *)(in_ECX[0x3bd] + 0x2c) + 4) == 0x455) {
      cVar2 = FUN_0041dc70(&local_10);
      if (cVar2 == '\0') {
LAB_004130e7:
        *(undefined1 *)(in_ECX + 0x3bc) = 0;
        *(undefined1 *)(in_ECX + 0x3c1) = 1;
        in_ECX[0x3bd] = 0;
      }
      else {
        FUN_0041ef40();
      }
    }
    else {
      (**(code **)(*in_ECX + 0x70))(&local_10);
      local_10 = local_10 - *(float *)(in_ECX[0x3bd] + 0xc);
      local_c = local_c - *(float *)(in_ECX[0x3bd] + 0x10);
      if ((0.001 <= ABS(local_10)) || (0.001 <= ABS(local_c))) goto LAB_004130e7;
      *(undefined1 *)((int)in_ECX + 0x54d) = 1;
    }
    in_ECX[0x74] = 0;
    in_ECX[0x75] = 0;
  }
  iVar1 = in_ECX[0x3bd];
  if (iVar1 == 0) {
LAB_00413149:
    if ((char)in_ECX[0x3bc] != '\0') {
      return;
    }
  }
  else if ((char)in_ECX[0x3bc] != '\0') {
    if ((*(char *)((int)in_ECX + 0x54d) != '\0') &&
       (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0x455)) {
      if ((*(byte *)(iVar1 + 0x1f0) & 2) == 0) {
        FUN_0041ed40();
      }
      else {
        FUN_0041ebb0(in_ECX);
      }
    }
    goto LAB_00413149;
  }
  if (in_ECX[0x3bf] != 0) {
    in_ECX[0x3bf] = in_ECX[0x3c0];
  }
  if (in_ECX[0x14c] == 0) {
LAB_004131ad:
    in_ECX[0x3bf] = 0;
    return;
  }
  if (((float)in_ECX[0x150] != 0.0) && (0.0 < (float)in_ECX[0x150])) {
    if ((float)in_ECX[0x75] == 0.0) goto LAB_004131ad;
    if ((float)in_ECX[0x75] <= 0.0) {
      in_ECX[0x3bf] = 0;
      return;
    }
  }
  return;
}

