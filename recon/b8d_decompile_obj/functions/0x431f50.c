// rea decompile_all
// name: FUN_00431f50
// address: 0x431f50
// body: available
// range: 0x431f50-0x43208c inclusive
// range: 0x432090-0x4320b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431f50(void)

{
  float fVar1;
  ushort uVar2;
  ushort *puVar3;
  ushort *puVar4;
  int in_ECX;
  int iVar5;
  int iVar6;
  
  puVar4 = *(ushort **)(in_ECX + 0x1c);
  do {
    while( true ) {
      if (puVar4 == (ushort *)0x0) {
        iVar5 = 0;
        if (0 < *(int *)(in_ECX + 0xc)) {
          iVar6 = 0;
          do {
            if ((*(byte *)(*(int *)(in_ECX + 0x10) + 0x38 + iVar6) & 1) != 0) {
              FUN_00432280();
            }
            iVar5 = iVar5 + 1;
            iVar6 = iVar6 + 0x108;
          } while (iVar5 < *(int *)(in_ECX + 0xc));
        }
        return;
      }
      *(int *)(puVar4 + 0x12) = *(int *)(puVar4 + 0x12) + 10;
      if (*(int *)(puVar4 + 0x12) <= *(int *)(puVar4 + 0x14)) break;
LAB_00431ff5:
      puVar3 = *(ushort **)(puVar4 + 0x18);
      *puVar4 = 0;
      if (puVar3 == (ushort *)0x0) {
        *(undefined4 *)(in_ECX + 0x20) = *(undefined4 *)(puVar4 + 0x1a);
      }
      else {
        *(undefined4 *)(puVar3 + 0x1a) = *(undefined4 *)(puVar4 + 0x1a);
      }
      if (*(int *)(puVar4 + 0x1a) == 0) {
        *(undefined4 *)(in_ECX + 0x1c) = *(undefined4 *)(puVar4 + 0x18);
        puVar4 = puVar3;
      }
      else {
        *(undefined4 *)(*(int *)(puVar4 + 0x1a) + 0x30) = *(undefined4 *)(puVar4 + 0x18);
        puVar4 = puVar3;
      }
    }
    *(float *)(puVar4 + 2) = *(float *)(puVar4 + 6) + *(float *)(puVar4 + 2);
    *(float *)(puVar4 + 4) = *(float *)(puVar4 + 8) + *(float *)(puVar4 + 4);
    uVar2 = *puVar4;
    if ((char)uVar2 < '\0') {
      *(float *)(puVar4 + 6) =
           (float)(&DAT_0062c988)
                  [(*(int *)(puVar4 + 0x12) << 10) / *(int *)(*(int *)(puVar4 + 0x16) + 0x70) &
                   0x3ff] * *(float *)(*(int *)(puVar4 + 0x16) + 0x74) + *(float *)(puVar4 + 6);
    }
    if (((uVar2 & 0x40) != 0) &&
       (*(float *)(*(int *)(puVar4 + 0x16) + 0x6c) < *(float *)(puVar4 + 4))) {
      *(float *)(puVar4 + 8) = -*(float *)(puVar4 + 8);
      *(undefined4 *)(puVar4 + 4) = *(undefined4 *)(*(int *)(puVar4 + 0x16) + 0x6c);
    }
    if ((uVar2 & 0x800) == 0) {
      if (((uVar2 & 0x1000) != 0) &&
         (*(float *)(*(int *)(puVar4 + 0x16) + 0x6c) < *(float *)(puVar4 + 4))) goto LAB_00431ff5;
    }
    else if (*(float *)(puVar4 + 4) < *(float *)(*(int *)(puVar4 + 0x16) + 0x6c)) goto LAB_00431ff5;
    *(float *)(puVar4 + 6) = *(float *)(puVar4 + 6) + *(float *)(*(int *)(puVar4 + 0x16) + 8);
    *(float *)(puVar4 + 8) = *(float *)(*(int *)(puVar4 + 0x16) + 0xc) + *(float *)(puVar4 + 8);
    fVar1 = *(float *)(*(int *)(puVar4 + 0x16) + 4);
    *(float *)(puVar4 + 6) = fVar1 * *(float *)(puVar4 + 6);
    *(float *)(puVar4 + 8) = fVar1 * *(float *)(puVar4 + 8);
    puVar4 = *(ushort **)(puVar4 + 0x18);
  } while( true );
}

