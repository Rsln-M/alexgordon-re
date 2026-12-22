// rea decompile_all
// name: FUN_004a9630
// address: 0x4a9630
// body: available
// range: 0x4a9630-0x4a964c inclusive
// range: 0x4a9650-0x4a972d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a9630(void)

{
  char cVar1;
  char *pcVar2;
  int unaff_EBX;
  int *piVar3;
  int iVar4;
  char local_24 [32];
  uint local_4;
  
  local_4 = DAT_006245e0 ^ (uint)local_24;
  piVar3 = (int *)(unaff_EBX + 0xf8);
  iVar4 = 4;
  do {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (*piVar3 < 4) {
      if (*(int *)(DAT_0062f8c0 + 0x34) < piVar3[*piVar3 + -4]) {
        *(int *)(piVar3[-6] + 0x60) = piVar3[-8];
      }
      else {
        *(int *)(piVar3[-6] + 0x60) = piVar3[-9];
      }
    }
    else {
      *(int *)(piVar3[-6] + 0x60) = piVar3[-7];
    }
    piVar3 = piVar3 + 0x18;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  __snprintf(local_24,0x20,"%07d",*(undefined4 *)(DAT_0062f8c0 + 0x34));
  pcVar2 = local_24;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(local_24,(int)pcVar2 - (int)(local_24 + 1));
  __security_check_cookie(local_4 ^ (uint)local_24);
  return;
}

