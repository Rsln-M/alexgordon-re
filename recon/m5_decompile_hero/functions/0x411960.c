// rea decompile_all
// name: FUN_00411960
// address: 0x411960
// body: available
// range: 0x411960-0x412307 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00411960(void)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int in_ECX;
  undefined4 local_6c;
  
  FUN_00408030();
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  *(undefined4 *)(in_ECX + 0x32) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x36) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x3a) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x3e) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x42) = 0;
  *(undefined4 *)(in_ECX + 0x46) = 0;
  *(undefined4 *)(in_ECX + 0x4a) = 0;
  *(undefined4 *)(in_ECX + 0x4e) = 0;
  *(ushort *)(in_ECX + 0x7a) = *(ushort *)(in_ECX + 0x7a) | 0xf;
  *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) | 3;
  *(undefined1 *)(in_ECX + 0x214) = 0;
  *(undefined2 *)(in_ECX + 0x6c) = 1;
  *(undefined2 *)(in_ECX + 0x78) = 0x3e9;
  FUN_004111f0(in_ECX);
  FUN_0040e940(in_ECX);
  *(undefined4 *)(in_ECX + 0x534) = 0;
  bVar1 = *(byte *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x141a);
  if (bVar1 == 0) {
LAB_00411a17:
    uVar2 = DAT_0062b8d8;
    local_6c = DAT_0062b8d0;
  }
  else {
    if (bVar1 < 3) {
      local_6c = DAT_0062b8dc;
      uVar2 = DAT_0062b8e4;
      goto LAB_00411a26;
    }
    if (bVar1 != 3) goto LAB_00411a17;
    uVar2 = DAT_0062b8f0;
    local_6c = DAT_0062b8e8;
  }
LAB_00411a26:
  FUN_00432100(0x41a00000,uVar2,1000,500,0);
  *(undefined4 *)(in_ECX + 0x638) = *(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174);
  FUN_00432100(0x420c0000,local_6c,500,500,0);
  *(undefined4 *)(in_ECX + 0x740) = *(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174);
  bVar1 = *(byte *)(*(int *)(in_ECX + 0x70) + 0x178);
  if (((bVar1 & 2) == 0) || ((bVar1 & 1) == 0)) {
    FUN_00432100(0x41200000,DAT_0062b894,500,500,0);
    FUN_00432100(0x41f00000,DAT_0062b898,500,500,0);
    FUN_00432100(0x40400000,DAT_0062b894,500,500,0);
    FUN_00432100(0x40a00000,DAT_0062b898,500,500,0);
    FUN_00432100(0x42480000,DAT_0062b894,500,500,0);
    FUN_00432100(0x42480000,DAT_0062b898,500,500,0);
    uVar2 = DAT_0062b8c8;
  }
  else {
    FUN_00432100(0x41200000,DAT_0062b830,500,500,0);
    FUN_00432100(0x41f00000,DAT_0062b834,500,500,0);
    FUN_00432100(0x40400000,DAT_0062b830,500,500,0);
    FUN_00432100(0x40a00000,DAT_0062b834,500,500,0);
    FUN_00432100(0x42480000,DAT_0062b830,500,500,0);
    FUN_00432100(0x42480000,DAT_0062b834,500,500,0);
    uVar2 = DAT_0062b8cc;
  }
  FUN_00432100(0x42c80000,uVar2,500,500,0);
  iVar3 = *(int *)(in_ECX + 0x70);
  *(undefined4 *)(in_ECX + 0x848) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0x950) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0xa58) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0xb60) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0xc68) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0xd70) = *(undefined4 *)(iVar3 + 0x174);
  *(undefined4 *)(in_ECX + 0xe78) = *(undefined4 *)(iVar3 + 0x174);
  iVar3 = FUN_0040e3f0("data\\objects\\hero\\shadow.tga",0);
  uVar2 = *(undefined4 *)(iVar3 + 0x84);
  *(undefined4 *)(in_ECX + 0xf28) = 0;
  *(undefined4 *)(in_ECX + 0xec4) = uVar2;
  iVar3 = FUN_0040e3f0("data\\objects\\hero\\wave.tga",0);
  *(undefined4 *)(in_ECX + 0x108c) = *(undefined4 *)(iVar3 + 0x84);
  return;
}

