// rea decompile_all
// name: FUN_0047bed0
// address: 0x47bed0
// body: available
// range: 0x47bed0-0x47c0b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047bed0(int param_1)

{
  int iVar1;
  int in_ECX;
  undefined4 uVar2;
  
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (param_1 == *(int *)(DAT_0062f8c0 + 0x68c)) {
    iVar1 = *(int *)(in_ECX + 0xfc);
    uVar2 = *(undefined4 *)(in_ECX + 0xa4);
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x238) = 0;
      *(undefined4 *)(iVar1 + 0x234) = uVar2;
      *(undefined1 *)(in_ECX + 0x14e0) = 0;
      return;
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
      iVar1 = *(int *)(in_ECX + 0xfc);
      uVar2 = *(undefined4 *)(in_ECX + 0xa4);
      if (iVar1 != 0) {
        *(undefined1 *)(iVar1 + 0x240) = 0;
        *(undefined4 *)(iVar1 + 0x23c) = uVar2;
        *(undefined1 *)(in_ECX + 0x14e0) = 0;
        return;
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
        iVar1 = *(int *)(in_ECX + 0xfc);
        uVar2 = *(undefined4 *)(in_ECX + 0xa4);
        if (iVar1 != 0) {
          *(undefined1 *)(iVar1 + 0x248) = 0;
          *(undefined4 *)(iVar1 + 0x244) = uVar2;
          *(undefined1 *)(in_ECX + 0x14e0) = 0;
          return;
        }
      }
      else {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if (param_1 == *(int *)(DAT_0062f8c0 + 0x698)) {
          iVar1 = *(int *)(in_ECX + 0xfc);
          uVar2 = *(undefined4 *)(in_ECX + 0xa4);
          if (iVar1 != 0) {
            *(undefined1 *)(iVar1 + 0x250) = 0;
            *(undefined4 *)(iVar1 + 0x24c) = uVar2;
            *(undefined1 *)(in_ECX + 0x14e0) = 0;
            return;
          }
        }
        else {
          iVar1 = FUN_0047e4f0();
          if (param_1 == *(int *)(iVar1 + 0x694)) {
            uVar2 = *(undefined4 *)(in_ECX + 0xa4);
          }
          else {
            iVar1 = FUN_0047e4f0();
            if (param_1 == *(int *)(iVar1 + 0x698)) {
              uVar2 = *(undefined4 *)(in_ECX + 0xa4);
            }
            else {
              iVar1 = FUN_0047e4f0();
              if (param_1 != *(int *)(iVar1 + 0x69c)) goto LAB_0047c0ab;
              uVar2 = *(undefined4 *)(in_ECX + 0xa4);
            }
          }
          FUN_00410810(uVar2);
        }
      }
    }
  }
LAB_0047c0ab:
  *(undefined1 *)(in_ECX + 0x14e0) = 0;
  return;
}

