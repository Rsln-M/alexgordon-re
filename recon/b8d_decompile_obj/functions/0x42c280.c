// rea decompile_all
// name: FUN_0042c280
// address: 0x42c280
// body: available
// range: 0x42c280-0x42c5ce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c280(int param_1)

{
  int *piVar1;
  rsize_t _DstSize;
  char cVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  int *_Dst;
  
  _Dst = *(int **)(param_1 + 0xc);
  if (*(int **)(param_1 + 0x10) < _Dst) {
    FUN_005c393c();
  }
  do {
    while( true ) {
      piVar1 = *(int **)(param_1 + 0x10);
      if (piVar1 < *(int **)(param_1 + 0xc)) {
        FUN_005c393c();
      }
      if (param_1 == -8) {
        FUN_005c393c();
      }
      if (_Dst == piVar1) {
        (**(code **)**(undefined4 **)(param_1 + 0x18))();
        return;
      }
      if (param_1 == -8) {
        FUN_005c393c();
      }
      if (*(int **)(param_1 + 0x10) <= _Dst) {
        FUN_005c393c();
      }
      cVar2 = FUN_0042be50();
      if (cVar2 == '\0') break;
      if (*(int **)(param_1 + 0x10) <= _Dst) {
        FUN_005c393c();
      }
      _Dst = _Dst + 1;
    }
    if ((*(int **)(param_1 + 0x10) <= _Dst) && (FUN_005c393c(), *(int **)(param_1 + 0x10) <= _Dst))
    {
      FUN_005c393c();
    }
    iVar4 = *(int *)(*(int *)(param_1 + 0x18) + 0xc);
    iVar3 = 0;
    if (0 < iVar4) {
      pbVar5 = (byte *)(*(int *)(*(int *)(param_1 + 0x18) + 0x10) + 0x38);
      do {
        if ((*pbVar5 & 1) == 0) break;
        iVar3 = iVar3 + 1;
        pbVar5 = pbVar5 + 0x108;
      } while (iVar3 < iVar4);
    }
    FUN_00432100(0x3f800000,DAT_0062b8bc,0x96,0,0);
    if ((*(int **)(param_1 + 0x10) <= _Dst) && (FUN_005c393c(), *(int **)(param_1 + 0x10) <= _Dst))
    {
      FUN_005c393c();
    }
    iVar4 = *(int *)(*(int *)(param_1 + 0x18) + 0xc);
    iVar3 = 0;
    if (0 < iVar4) {
      pbVar5 = (byte *)(*(int *)(*(int *)(param_1 + 0x18) + 0x10) + 0x38);
      do {
        if ((*pbVar5 & 1) == 0) break;
        iVar3 = iVar3 + 1;
        pbVar5 = pbVar5 + 0x108;
      } while (iVar3 < iVar4);
    }
    FUN_00432100(0x40000000,DAT_0062b8c0,0xfa,0x96,0);
    if ((*(int **)(param_1 + 0x10) <= _Dst) && (FUN_005c393c(), *(int **)(param_1 + 0x10) <= _Dst))
    {
      FUN_005c393c();
    }
    iVar4 = *(int *)(*(int *)(param_1 + 0x18) + 0xc);
    iVar3 = 0;
    if (0 < iVar4) {
      pbVar5 = (byte *)(*(int *)(*(int *)(param_1 + 0x18) + 0x10) + 0x38);
      do {
        if ((*pbVar5 & 1) == 0) break;
        iVar3 = iVar3 + 1;
        pbVar5 = pbVar5 + 0x108;
      } while (iVar3 < iVar4);
    }
    FUN_00432100(0x40000000,DAT_0062b8c4,0xfa,0x96,0);
    if (*(int **)(param_1 + 0x10) <= _Dst) {
      FUN_005c393c();
    }
    *(byte *)(*_Dst + 0x40) = *(byte *)(*_Dst + 0x40) & 0xfe;
    iVar4 = *(int *)(param_1 + 0x10) - (int)(_Dst + 1) >> 2;
    if (0 < iVar4) {
      _DstSize = iVar4 * 4;
      _memmove_s(_Dst,_DstSize,_Dst + 1,_DstSize);
    }
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -4;
  } while( true );
}

