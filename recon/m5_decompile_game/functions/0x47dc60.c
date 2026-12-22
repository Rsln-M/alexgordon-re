// rea decompile_all
// name: FUN_0047dc60
// address: 0x47dc60
// body: available
// range: 0x47dc60-0x47dda4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047dc60(int param_1)

{
  uint *puVar1;
  byte bVar2;
  short sVar3;
  int iVar4;
  undefined4 *puVar5;
  int in_ECX;
  byte *local_c;
  
  FUN_00410980(param_1);
  sVar3 = *(short *)(*(int *)(param_1 + 0x2c) + 4);
  if (sVar3 == 0x44f) {
    local_c = *(byte **)(param_1 + 0x238);
  }
  else {
    if (sVar3 != 0x45e) {
      return;
    }
    local_c = *(byte **)(param_1 + 0x248);
  }
  if (local_c == (byte *)0x0) {
    return;
  }
  bVar2 = *local_c;
  if (((bVar2 < 0xc) || (bVar2 < 0xe)) || (bVar2 != 0x12)) {
    FUN_0047db80(in_ECX + -0xa0);
  }
  else if (sVar3 == 0x44f) {
    iVar4 = FUN_0047e4f0();
    puVar1 = (uint *)(iVar4 + 0x40 + (*(int *)(iVar4 + 0x28) + *(int *)(iVar4 + 0x20) * 0x14) * 8);
    *puVar1 = *puVar1 | 1 << (*(byte *)(param_1 + 0x23c) & 0x1f);
    FUN_0047db80(in_ECX + -0xa0);
  }
  switch(*local_c) {
  case 0xe:
    iVar4 = 0;
    local_c = (byte *)0x2710;
    break;
  case 0xf:
    iVar4 = 1;
    local_c = (byte *)0x2710;
    break;
  case 0x10:
    iVar4 = 2;
    goto LAB_0047dd62;
  case 0x11:
    iVar4 = 3;
LAB_0047dd62:
    local_c = (byte *)0x3a98;
    break;
  default:
    goto switchD_0047dd34_default;
  }
  puVar5 = (undefined4 *)FUN_0047db40();
  if (puVar5 == (undefined4 *)0x0) {
    puVar5 = (undefined4 *)(iVar4 * 0x5c + 0x159c + in_ECX);
    FUN_00405ea0(puVar5);
  }
  *puVar5 = local_c;
  puVar5[1] = local_c;
switchD_0047dd34_default:
  return;
}

