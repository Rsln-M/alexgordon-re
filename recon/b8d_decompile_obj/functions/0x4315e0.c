// rea decompile_all
// name: FUN_004315e0
// address: 0x4315e0
// body: available
// range: 0x4315e0-0x431618 inclusive
// range: 0x431620-0x4316b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004315e0(uint param_1)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int unaff_ESI;
  uint unaff_EDI;
  
  *(uint *)(unaff_ESI + 0xc) = unaff_EDI;
  iVar2 = thunk_FUN_005c324a(-(uint)((int)((ulonglong)unaff_EDI * 0x108 >> 0x20) != 0) |
                             (uint)((ulonglong)unaff_EDI * 0x108));
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar5 = unaff_EDI - 1;
    if (-1 < iVar5) {
      puVar4 = (undefined4 *)(iVar2 + 0xe4);
      do {
        *(undefined2 *)(puVar4 + -0x39) = 0;
        *(undefined1 *)(puVar4 + -0x2b) = 0;
        *puVar4 = 0;
        puVar4 = puVar4 + 0x42;
        iVar5 = iVar5 + -1;
      } while (-1 < iVar5);
    }
  }
  *(int *)(unaff_ESI + 0x10) = iVar2;
  iVar2 = 0;
  if (0 < *(int *)(unaff_ESI + 0xc)) {
    iVar5 = 0;
    do {
      *(int *)(*(int *)(unaff_ESI + 0x10) + 0xc0 + iVar5) = unaff_ESI;
      iVar2 = iVar2 + 1;
      iVar5 = iVar5 + 0x108;
    } while (iVar2 < *(int *)(unaff_ESI + 0xc));
  }
  *(uint *)(unaff_ESI + 4) = param_1;
  puVar3 = (undefined2 *)
           thunk_FUN_005c324a(-(uint)((int)((ulonglong)param_1 * 0x38 >> 0x20) != 0) |
                              (uint)((ulonglong)param_1 * 0x38));
  puVar1 = puVar3;
  if (puVar3 == (undefined2 *)0x0) {
    puVar3 = (undefined2 *)0x0;
  }
  else {
    while (param_1 = param_1 - 1, -1 < (int)param_1) {
      *puVar1 = 0;
      puVar1 = puVar1 + 0x1c;
    }
  }
  *(undefined4 *)(unaff_ESI + 0x1c) = 0;
  *(undefined4 *)(unaff_ESI + 0x20) = 0;
  *(undefined2 **)(unaff_ESI + 8) = puVar3;
  *(undefined4 *)(unaff_ESI + 0x14) = 0;
  *(undefined4 *)(unaff_ESI + 0x18) = 0;
  return;
}

