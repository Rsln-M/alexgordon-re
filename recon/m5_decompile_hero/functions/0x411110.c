// rea decompile_all
// name: FUN_00411110
// address: 0x411110
// body: available
// range: 0x411110-0x4111eb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00411110(void)

{
  undefined1 *in_EAX;
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  byte bVar4;
  uint *puVar5;
  
  in_EAX[3] = in_EAX[2];
  in_EAX[1] = *in_EAX;
  in_EAX[100] = in_EAX[99];
  in_EAX[5] = in_EAX[4];
  in_EAX[9] = in_EAX[8];
  in_EAX[7] = in_EAX[6];
  uVar3 = 0;
  bVar4 = 9;
  bVar1 = 0;
  puVar5 = (uint *)(in_EAX + 0xc);
  do {
    if (((char)puVar5[1] != '\0') && (uVar3 < *puVar5)) {
      uVar3 = *puVar5;
      bVar4 = bVar1;
    }
    bVar1 = bVar1 + 1;
    puVar5 = puVar5 + 2;
  } while (bVar1 < 2);
  if (bVar4 == 0) {
    uVar2 = 0xff;
  }
  else {
    uVar2 = bVar4 == 1;
  }
  *in_EAX = uVar2;
  in_EAX[99] = uVar2;
  bVar4 = 9;
  uVar3 = 0;
  bVar1 = 2;
  puVar5 = (uint *)(in_EAX + 0x1c);
  do {
    if (((char)puVar5[1] != '\0') && (uVar3 < *puVar5)) {
      uVar3 = *puVar5;
      bVar4 = bVar1;
    }
    bVar1 = bVar1 + 1;
    puVar5 = puVar5 + 2;
  } while (bVar1 < 4);
  if (bVar4 == 2) {
    uVar2 = 0xff;
  }
  else {
    uVar2 = bVar4 == 3;
  }
  in_EAX[2] = uVar2;
  if ((in_EAX[0x30] == '\0') && (in_EAX[0x38] == '\0')) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  in_EAX[4] = uVar2;
  if ((in_EAX[0x40] == '\0') && (in_EAX[0x48] == '\0')) {
    in_EAX[6] = 0;
    in_EAX[8] = in_EAX[0x50];
    return;
  }
  in_EAX[6] = 1;
  in_EAX[8] = in_EAX[0x50];
  return;
}

