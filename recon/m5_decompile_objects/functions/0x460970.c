// rea decompile_all
// name: FUN_00460970
// address: 0x460970
// body: available
// range: 0x460970-0x460af4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00460970(int param_1,int *param_2,uint *param_3)

{
  int iVar1;
  char cVar2;
  void *_Dst;
  undefined4 uVar3;
  int iVar4;
  short *psVar5;
  uint uVar6;
  int iStack_10;
  char *pcStack_c;
  
  _Dst = (void *)thunk_FUN_005c324a(-(uint)((int)((ulonglong)*param_3 * 2 >> 0x20) != 0) |
                                    (uint)((ulonglong)*param_3 * 2));
  *(void **)(param_1 + 0x274) = _Dst;
  _memset(_Dst,0,*param_3 * 2);
  *(uint *)(param_1 + 0x264) = *param_3;
  *(uint *)(param_1 + 0x268) = param_3[1];
  uVar3 = thunk_FUN_005c324a(*param_3 * param_3[1]);
  *(undefined4 *)(param_1 + 0x26c) = uVar3;
  (**(code **)(*param_2 + 0x78))();
  (**(code **)(*param_2 + 0x8c))();
  pcStack_c = *(char **)(param_1 + 0x26c);
  iStack_10 = 0;
  if (0 < (int)param_3[1]) {
    do {
      uVar6 = *param_3;
      iVar4 = 0;
      if (0 < (int)uVar6) {
        do {
          iVar1 = iVar4 + 1;
          cVar2 = FUN_00460b00((param_2[10] * iStack_10) / (int)param_3[1],
                               (iVar1 * param_2[9]) / (int)uVar6,
                               (param_2[10] * (iStack_10 + 1)) / (int)param_3[1]);
          *pcStack_c = cVar2;
          if (cVar2 != '\0') {
            psVar5 = (short *)(*(int *)(param_1 + 0x274) + iVar4 * 2);
            *psVar5 = *psVar5 + 1;
          }
          uVar6 = *param_3;
          pcStack_c = pcStack_c + 1;
          iVar4 = iVar1;
        } while (iVar1 < (int)uVar6);
      }
      iStack_10 = iStack_10 + 1;
    } while (iStack_10 < (int)param_3[1]);
  }
  iVar4 = 0;
  *(undefined2 *)(param_1 + 0x270) = 0;
  if (0 < (int)*param_3) {
    psVar5 = *(short **)(param_1 + 0x274);
    do {
      if (*psVar5 != 0) {
        *(short *)(param_1 + 0x270) = *(short *)(param_1 + 0x270) + 1;
      }
      iVar4 = iVar4 + 1;
      psVar5 = psVar5 + 1;
    } while (iVar4 < (int)*param_3);
  }
  return;
}

