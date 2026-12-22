// rea decompile_all
// name: FUN_0047fb00
// address: 0x47fb00
// body: available
// range: 0x47fb00-0x47fe03 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0047fc24) */

void FUN_0047fb00(void)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  undefined1 auStack_4a [34];
  void *pvStack_28;
  undefined1 uStack_24;
  void *pvStack_14;
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_005e9776;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_0048a960(DAT_006245e0 ^ (uint)(auStack_4a + -0xe));
  if (*(int *)(in_ECX + 0x680) != 0) {
    (**(code **)(**(int **)(*(int *)(in_ECX + 0x680) + 0xa0) + 0x54))(0x3f000000);
    (**(code **)(**(int **)(in_ECX + 0x680) + 0x44))();
  }
  if (*(int *)(in_ECX + 0x680) != 0) {
    (**(code **)(**(int **)(*(int *)(in_ECX + 0x680) + 0xa0) + 0x54))(0x3f000000);
    (**(code **)(**(int **)(in_ECX + 0x680) + 0x44))();
  }
  pvStack_10 = (void *)0xf;
  pvStack_14 = (void *)0x0;
  uStack_24 = 0;
  FUN_00403ad0(&DAT_005ffffc,4);
  uStack_4 = 0;
  (**(code **)(**(int **)(in_ECX + 0x62c) + 0x38))(&pvStack_28);
  puStack_8 = (undefined1 *)0xffffffff;
  if ((void *)0xf < pvStack_14) {
    _free(pvStack_28);
  }
  FUN_00403ad0(&DAT_005ffffc,4);
  puStack_8 = (undefined1 *)0x1;
  iVar2 = FUN_004f97f0();
  puStack_8 = (undefined1 *)0xffffffff;
  cVar1 = (**(code **)(**(int **)(in_ECX + 0x62c) + 0x30))();
  if (cVar1 != '\0') {
    do {
      *(int *)(in_ECX + 0x508) = *(int *)(in_ECX + 0x508) + 1;
      if (*(char *)(in_ECX + 0x341) != '\0') {
        ExceptionList = pvStack_10;
        return;
      }
      if (*(int *)(in_ECX + 0x680) != 0) {
        (**(code **)(**(int **)(*(int *)(in_ECX + 0x680) + 0xa0) + 0x54))
                  (((float)*(int *)(in_ECX + 0x508) / (float)iVar2) * 0.3 + 0.5);
        (**(code **)(**(int **)(in_ECX + 0x680) + 0x44))();
      }
      cVar1 = (**(code **)(**(int **)(in_ECX + 0x62c) + 0x30))();
    } while (cVar1 != '\0');
  }
  cVar1 = FUN_004f5ad0();
  if ((cVar1 == '\0') && (cVar1 = FUN_00481770(), cVar1 != '\0')) {
    FUN_00496450();
    FUN_0047ef00();
    FUN_0042ca60();
    FUN_00480e20();
    iVar2 = FUN_005c324a(0x28);
    puStack_8 = (undefined1 *)0x2;
    if (iVar2 == 0) {
      DAT_0062b828 = 0;
    }
    else {
      DAT_0062b828 = FUN_00480d20(iVar2);
    }
    puStack_8 = (undefined1 *)0xffffffff;
    *(undefined1 *)(DAT_0062b828 + 0x24) = 1;
    FUN_0040e3f0("DATA\\DESIGN0\\MAP00.TGA",0);
    FUN_0040e3f0("DATA\\DESIGN0\\MAP01.TGA",0);
    FUN_0040e3f0("DATA\\DESIGN0\\MAP02.TGA",0);
    iVar2 = FUN_005c324a(0x48);
    puStack_8 = (undefined1 *)0x3;
    if (iVar2 == 0) {
      DAT_0062f238 = 0;
    }
    else {
      DAT_0062f238 = FUN_0047fe10(iVar2);
    }
    puStack_8 = (undefined1 *)0xffffffff;
    FUN_004869a0();
    *(undefined1 *)(DAT_0062b828 + 0x24) = 0;
    FUN_00480760();
    if (*(int *)(in_ECX + 0x680) != 0) {
      (**(code **)(**(int **)(*(int *)(in_ECX + 0x680) + 0xa0) + 0x54))(0x3f800000);
      ExceptionList = pvStack_14;
      return;
    }
  }
  else {
    FUN_00516c60(0);
    *(undefined1 *)(in_ECX + 0x4fd) = 1;
  }
  ExceptionList = pvStack_10;
  return;
}

