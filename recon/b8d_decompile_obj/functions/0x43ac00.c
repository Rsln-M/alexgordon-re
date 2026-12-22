// rea decompile_all
// name: FUN_0043ac00
// address: 0x43ac00
// body: available
// range: 0x43ac00-0x43ac88 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043ac00(void)

{
  void *_Src;
  undefined4 *puVar1;
  uint uVar2;
  char cVar3;
  float *pfVar4;
  undefined4 *unaff_EBX;
  uint uVar5;
  int unaff_EDI;
  
  uVar2 = *(uint *)(unaff_EDI + 0x500);
  if (uVar2 < 0x40) {
    cVar3 = FUN_0043ac90();
    if (cVar3 == '\0') {
      uVar5 = 0;
      if (uVar2 != 0) {
        pfVar4 = (float *)(unaff_EDI + 8);
        do {
          if ((float)unaff_EBX[2] < *pfVar4) break;
          uVar5 = uVar5 + 1;
          pfVar4 = pfVar4 + 5;
        } while (uVar5 < uVar2);
      }
      if (uVar5 < uVar2) {
        _Src = (void *)(unaff_EDI + uVar5 * 0x14);
        _memmove((void *)((int)_Src + 0x14),_Src,(uVar2 - uVar5) * 0x14);
      }
      puVar1 = (undefined4 *)(unaff_EDI + uVar5 * 0x14);
      *puVar1 = *unaff_EBX;
      puVar1[1] = unaff_EBX[1];
      puVar1[2] = unaff_EBX[2];
      puVar1[3] = unaff_EBX[3];
      puVar1[4] = unaff_EBX[4];
      *(int *)(unaff_EDI + 0x500) = *(int *)(unaff_EDI + 0x500) + 1;
    }
  }
  return;
}

