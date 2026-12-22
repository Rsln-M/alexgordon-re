// rea decompile_all
// name: FUN_0047e2c0
// address: 0x47e2c0
// body: available
// range: 0x47e2c0-0x47e472 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e2c0(void)

{
  ushort *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int *piVar6;
  int unaff_EBX;
  int iVar7;
  uint uVar8;
  
  if (*(char *)(unaff_EBX + 0x14b9) != '\0') {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    iVar7 = DAT_0062f8c0;
    iVar3 = FUN_0047e700();
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
      iVar7 = DAT_0062f8c0;
    }
    if (iVar7 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
      iVar7 = DAT_0062f8c0;
    }
    *(int *)(iVar7 + 0x40) = *(int *)(iVar7 + 0x40) - iVar3;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    *(undefined4 *)
     (DAT_0062f8c0 + 0x48 +
     (*(int *)(DAT_0062f8c0 + 0x30) + *(int *)(DAT_0062f8c0 + 0x28) * 0x14) * 8) = 0;
    return;
  }
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  uVar4 = FUN_0047e700();
  *(undefined4 *)(unaff_EBX + 0x1490) = uVar4;
  uVar8 = 0;
  do {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if ((*(uint *)(DAT_0062f8c0 + 0x48 +
                  (*(int *)(DAT_0062f8c0 + 0x30) + *(int *)(DAT_0062f8c0 + 0x28) * 0x14) * 8) &
        1 << ((byte)uVar8 & 0x1f)) != 0) {
      uVar5 = 0;
      if (*(int *)(*(int *)(unaff_EBX + 0xa8) + 0xac) != 0) {
        piVar2 = *(int **)(*(int *)(unaff_EBX + 0xa8) + 0xa4);
        piVar6 = piVar2;
        do {
          iVar7 = *piVar6;
          if (((*(short *)(*(int *)(iVar7 + 0x2c) + 4) == 0x44f) &&
              (**(char **)(iVar7 + 0x238) == '\x12')) && (*(ushort *)(iVar7 + 0x23c) == uVar8)) {
            puVar1 = (ushort *)(piVar2[uVar5] + 0x30);
            *puVar1 = *puVar1 & 0xfffe;
            break;
          }
          uVar5 = uVar5 + 1;
          piVar6 = piVar6 + 1;
        } while (uVar5 < *(uint *)(*(int *)(unaff_EBX + 0xa8) + 0xac));
      }
    }
    uVar8 = uVar8 + 1;
    if (0x1d < uVar8) {
      return;
    }
  } while( true );
}

