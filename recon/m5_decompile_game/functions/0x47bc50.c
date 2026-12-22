// rea decompile_all
// name: FUN_0047bc50
// address: 0x47bc50
// body: available
// range: 0x47bc50-0x47becc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047bc50(int param_1)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  undefined4 uVar3;
  
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (param_1 == *(int *)(DAT_0062f8c0 + 0x68c)) {
    iVar2 = *(int *)(in_ECX + 0xfc);
    uVar3 = *(undefined4 *)(in_ECX + 0xa4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x238) = 1;
      *(undefined4 *)(iVar2 + 0x234) = uVar3;
    }
    if (*(int *)(in_ECX + 0xfc) != 0) {
      FUN_0041c160();
    }
  }
  else {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (param_1 == *(int *)(DAT_0062f8c0 + 0x690)) {
      iVar2 = *(int *)(in_ECX + 0xfc);
      uVar3 = *(undefined4 *)(in_ECX + 0xa4);
      if (iVar2 != 0) {
        *(undefined1 *)(iVar2 + 0x240) = 1;
        *(undefined4 *)(iVar2 + 0x23c) = uVar3;
      }
      if (*(int *)(in_ECX + 0xfc) != 0) {
        FUN_0041c160();
      }
    }
    else {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      if (param_1 == *(int *)(DAT_0062f8c0 + 0x694)) {
        iVar2 = *(int *)(in_ECX + 0xfc);
        uVar3 = *(undefined4 *)(in_ECX + 0xa4);
        if (iVar2 != 0) {
          *(undefined1 *)(iVar2 + 0x248) = 1;
          *(undefined4 *)(iVar2 + 0x244) = uVar3;
        }
        FUN_004107e0(1);
      }
      else {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if (param_1 == *(int *)(DAT_0062f8c0 + 0x698)) {
          iVar2 = *(int *)(in_ECX + 0xfc);
          uVar3 = *(undefined4 *)(in_ECX + 0xa4);
          if (iVar2 != 0) {
            *(undefined1 *)(iVar2 + 0x250) = 1;
            *(undefined4 *)(iVar2 + 0x24c) = uVar3;
          }
          FUN_004107e0(1);
        }
        else {
          iVar2 = FUN_0047e4f0();
          if (param_1 == *(int *)(iVar2 + 0x694)) {
            uVar3 = *(undefined4 *)(in_ECX + 0xa4);
          }
          else {
            iVar2 = FUN_0047e4f0();
            if (param_1 == *(int *)(iVar2 + 0x698)) {
              uVar3 = *(undefined4 *)(in_ECX + 0xa4);
            }
            else {
              iVar2 = FUN_0047e4f0();
              if (param_1 != *(int *)(iVar2 + 0x69c)) {
                if (param_1 == 0x1b) {
                  FUN_004789e0();
                }
                goto LAB_0047beb2;
              }
              uVar3 = *(undefined4 *)(in_ECX + 0xa4);
            }
          }
          FUN_00410810(uVar3);
          FUN_004107e0(0);
        }
      }
    }
  }
LAB_0047beb2:
  cVar1 = *(char *)(in_ECX + 0x14e0);
  *(undefined1 *)(in_ECX + 0x14e0) = 1;
  if (cVar1 != '\x01') {
    *(undefined1 *)(in_ECX + 0x14e1) = 1;
  }
  return;
}

