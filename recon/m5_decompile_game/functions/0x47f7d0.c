// rea decompile_all
// name: FUN_0047f7d0
// address: 0x47f7d0
// body: available
// range: 0x47f7d0-0x47fafe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0047fa57) */

void FUN_0047f7d0(void)

{
  char cVar1;
  int *piVar2;
  int *in_ECX;
  code *pcVar3;
  bool bVar4;
  void *pvStack_80;
  void *local_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  
  uStack_44 = 0xffffffff;
  puStack_48 = &LAB_005eaee3;
  local_4c = ExceptionList;
  ExceptionList = &local_4c;
  FUN_00517d10();
  DAT_0062f224 = in_ECX;
  FUN_00495440();
  cVar1 = FUN_00494e10();
  if (cVar1 == '\0') {
    DAT_006273a6 = 1;
    DAT_006273a7 = 1;
    DAT_006273ad = 1;
    (**(code **)(*in_ECX + 0xf0))();
    pcVar3 = *(code **)(*in_ECX + 0xf4);
  }
  else {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    DAT_006273a7 = *(undefined1 *)(DAT_0062f8c0 + 0x1d);
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    DAT_006273a6 = *(undefined1 *)(DAT_0062f8c0 + 0x1c);
    DAT_006273ad = 1;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    (**(code **)(*in_ECX + 0xf0))();
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    pcVar3 = *(code **)(*in_ECX + 0xf4);
  }
  (*pcVar3)();
  FUN_0047ee30();
  (**(code **)(*DAT_0062f2f0 + 0x10c))();
  FUN_00495d70();
  piVar2 = (int *)FUN_005c324a();
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    FUN_00520e20();
    *piVar2 = (int)Sexy::CFade::vftable;
    piVar2[0x24] = -1;
    piVar2[0x23] = -1;
  }
  in_ECX[0x18e] = (int)piVar2;
  (**(code **)(*piVar2 + 0xa0))();
  (**(code **)(*(int *)in_ECX[200] + 0xc))();
  FUN_00403ad0("data/data.xml",0xd);
  FUN_00516bf0();
  FUN_00403ad0();
  cVar1 = (**(code **)(*(int *)in_ECX[0x18b] + 0x3c))();
  if ((cVar1 == '\0') || (cVar1 = FUN_00483470(), cVar1 == '\0')) {
    *(undefined1 *)((int)in_ECX + 0x4fd) = 1;
    FUN_00516c60();
    ExceptionList = pvStack_80;
    return;
  }
  bVar4 = DAT_00628b04 == 0;
  *(undefined4 *)(in_ECX[0x18e] + 0x88) = 0;
  *(undefined4 *)(in_ECX[0x18e] + 0x8c) = 0xffffffff;
  if (bVar4) {
    *(undefined4 *)(in_ECX[0x18e] + 0x90) = 1;
  }
  else {
    *(undefined4 *)(in_ECX[0x18e] + 0x90) = 0;
  }
  FUN_0047ff60();
  ExceptionList = pvStack_80;
  return;
}

