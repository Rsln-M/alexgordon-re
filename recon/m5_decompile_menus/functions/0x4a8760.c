// rea decompile_all
// name: FUN_004a8760
// address: 0x4a8760
// body: available
// range: 0x4a8760-0x4a8859 inclusive
// range: 0x4a8860-0x4a8a02 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a8760(void)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  int in_ECX;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  char local_108 [260];
  uint local_4;
  
  local_4 = DAT_006245e0 ^ (uint)local_108;
  iVar6 = *(int *)(in_ECX + 0x14e0);
  if (iVar6 == 0) goto LAB_004a89ed;
  uVar7 = 0;
  iVar8 = 0;
  if (*(int *)(iVar6 + 0x1d0) == 0) goto LAB_004a89ed;
  do {
    iVar6 = *(int *)(*(int *)(iVar6 + 0x1c8) + uVar7 * 4);
    if (*(short *)(*(int *)(iVar6 + 0x2c) + 4) == 0xd3) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar8 = iVar6;
      if (*(uint *)(DAT_0062f8c0 + 0x28) == (uint)*(byte *)(iVar6 + 0x1c0)) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if (*(uint *)(DAT_0062f8c0 + 0x30) == (uint)*(byte *)(iVar6 + 0x1c1)) break;
      }
    }
    iVar6 = *(int *)(in_ECX + 0x14e0);
    uVar7 = uVar7 + 1;
  } while (uVar7 < *(uint *)(iVar6 + 0x1d0));
  if (iVar8 == 0) goto LAB_004a89ed;
  uVar2 = *(uint *)(*(int *)(in_ECX + 0x14e0) + 0x1d0);
  uVar7 = uVar7 + 1;
  iVar6 = 0;
  if (uVar7 < uVar2) {
    iVar3 = *(int *)(*(int *)(in_ECX + 0x14e0) + 0x1c8);
    piVar5 = (int *)(iVar3 + uVar7 * 4);
    do {
      if (*(short *)(*(int *)(*piVar5 + 0x2c) + 4) == 0xd3) {
        iVar6 = *(int *)(iVar3 + uVar7 * 4);
        break;
      }
      uVar7 = uVar7 + 1;
      piVar5 = piVar5 + 1;
    } while (uVar7 < uVar2);
  }
  __snprintf(local_108,0x104,"DATA\\MAPS\\map%d-%d.map",*(byte *)(iVar8 + 0x1c0) + 1,
             *(byte *)(iVar8 + 0x1c1) + 1);
  pcVar4 = local_108;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(local_108,(int)pcVar4 - (int)(local_108 + 1));
  pcVar4 = (char *)(iVar8 + 0x1c9);
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0((char *)(iVar8 + 0x1c9),(int)pcVar4 - (iVar8 + 0x1ca));
  DAT_0062f221 = *(undefined1 *)(iVar8 + 0x1c8);
  if (iVar6 == 0) {
    DAT_0062f21b = 1;
LAB_004a8922:
    DAT_0062f220 = 1;
  }
  else {
    DAT_0062f21b = 0;
    if (*(char *)(iVar6 + 0x1c0) != *(char *)(iVar8 + 0x1c0)) goto LAB_004a8922;
    DAT_0062f220 = 0;
  }
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (*(int *)(DAT_0062f8c0 + 0x30) == 0) {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (*(int *)(DAT_0062f8c0 + 0x28) == 0) {
      FUN_0047ff00(3);
      goto LAB_004a89ed;
    }
  }
  iVar6 = DAT_0062f224;
  piVar5 = (int *)(DAT_0062f224 + 0x638);
  *(undefined4 *)(*(int *)(DAT_0062f224 + 0x638) + 0x8c) = 0xd;
  *(undefined4 *)(*piVar5 + 0x90) = 0xe;
  *(undefined4 *)(*piVar5 + 0x94) = 0;
  (**(code **)(**(int **)(iVar6 + 800) + 0x2c))(*piVar5);
  *(undefined4 *)(*piVar5 + 0x88) = 1;
LAB_004a89ed:
  __security_check_cookie(local_4 ^ (uint)local_108);
  return;
}

