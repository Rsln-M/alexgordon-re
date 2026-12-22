// rea decompile_all
// name: FUN_004a8f30
// address: 0x4a8f30
// body: available
// range: 0x4a8f30-0x4a907a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_004a8f30(int param_1)

{
  int iVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  int unaff_ESI;
  int unaff_EDI;
  
  iVar4 = *(int *)(unaff_ESI + 0x14e0);
  uVar5 = 0;
  if (*(int *)(iVar4 + 0x1d0) != 0) {
    do {
      iVar4 = *(int *)(*(int *)(iVar4 + 0x1c8) + uVar5 * 4);
      if (*(short *)(*(int *)(iVar4 + 0x2c) + 4) == 0xd3) {
        iVar1 = *(int *)(iVar4 + 0x28);
        fVar2 = *(float *)(iVar4 + 0x14) + *(float *)(iVar4 + 0xc);
        fVar3 = *(float *)(iVar4 + 0x18) + *(float *)(iVar4 + 0x10);
        if (((((int)ROUND(_DAT_0062f550 +
                          _DAT_00628aac + (fVar2 - _DAT_0062f548 * *(float *)(iVar1 + 0x1c0))) <=
               unaff_EDI) &&
             (unaff_EDI <
              (int)ROUND(_DAT_0062f550 +
                         ((*(float *)(iVar4 + 0x1c) + fVar2) -
                         *(float *)(iVar1 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac))) &&
            ((int)ROUND(_DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c)) <=
             param_1)) &&
           (param_1 < (int)ROUND(((*(float *)(iVar4 + 0x20) + fVar3) -
                                 *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                                 _DAT_0062f554))) {
          return iVar4;
        }
      }
      iVar4 = *(int *)(unaff_ESI + 0x14e0);
      uVar5 = uVar5 + 1;
    } while (uVar5 < *(uint *)(iVar4 + 0x1d0));
  }
  return 0;
}

