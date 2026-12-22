// rea decompile_all
// name: FUN_0043e550
// address: 0x43e550
// body: available
// range: 0x43e550-0x43e992 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043e550(void)

{
  ushort uVar1;
  char cVar2;
  int iVar3;
  int in_ECX;
  byte bVar4;
  uint uVar5;
  float10 fVar6;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  int local_10;
  int local_c;
  
  FUN_00401450();
  if (((((*(ushort *)(in_ECX + 0x274) & 0x20) != 0) && ((*(ushort *)(in_ECX + 0x274) & 0x40) != 0))
      && (0.0 < *(float *)(in_ECX + 0x1cc))) && (0.0 < *(float *)(in_ECX + 0x1c8))) {
    local_2c = 0.0;
    local_28 = *(float *)(in_ECX + 0x1cc);
    local_24 = *(float *)(in_ECX + 0x1c8) + *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc);
    local_20 = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10);
    FUN_0043b5b0(&local_24,&local_2c,0x62);
    if ((local_10 == 0) && (local_c == 0)) {
      *(ushort *)(in_ECX + 0x274) = *(ushort *)(in_ECX + 0x274) & 0xffdf;
      *(undefined2 *)(in_ECX + 0x218) = 0x66;
      *(undefined2 *)(in_ECX + 0x21a) = 0x62;
    }
  }
  uVar1 = *(ushort *)(in_ECX + 0x274);
  if ((uVar1 & 0x10) != 0) {
    local_2c = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    local_24 = *(float *)(in_ECX + 0x1c) + local_2c;
    local_28 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
    local_20 = *(float *)(in_ECX + 0x20) + local_28;
    cVar2 = FUN_00406230();
    if (cVar2 == '\0') {
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      return;
    }
  }
  if (((uVar1 & 4) != 0) && (0.1 < *(float *)(in_ECX + 0x220))) {
    *(float *)(in_ECX + 0x248) =
         *(float *)(in_ECX + 0x244) * *(float *)(in_ECX + 0x220) + *(float *)(in_ECX + 0x248);
  }
  if ((uVar1 & 8) == 0) {
    *(int *)(in_ECX + 0x284) = *(int *)(in_ECX + 0x284) + 100;
  }
  else {
    local_2c = *(float *)(in_ECX + 0x220) * 100.0;
    *(int *)(in_ECX + 0x284) = *(int *)(in_ECX + 0x284) + (int)ROUND(local_2c);
  }
  FUN_00408640(in_ECX + 0x26c,0x3f800000);
  *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x22c) + *(float *)(in_ECX + 0x1d0);
  *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x230) + *(float *)(in_ECX + 0x1d4);
  *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x234) * *(float *)(in_ECX + 0x1d0);
  *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x238) * *(float *)(in_ECX + 0x1d4);
  if (*(char *)(in_ECX + 0x276) != '\0') {
    if ((*(int *)(DAT_0062f224 + 0x4b4) != 0) && (*(int **)(in_ECX + 0x270) != (int *)0x0)) {
      (**(code **)(**(int **)(in_ECX + 0x270) + 4))();
      *(undefined4 *)(in_ECX + 0x270) = 0;
    }
    *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x23c) * *(float *)(in_ECX + 0x1d0);
    *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x240) * *(float *)(in_ECX + 0x1d4);
    if ((*(char *)(in_ECX + 0x24c) != '\0') && (0.2 < *(float *)(in_ECX + 0x220))) {
      FUN_004086f0((char *)(in_ECX + 0x24c),*(undefined4 *)(in_ECX + 0x220));
    }
    if (0.5 < *(float *)(in_ECX + 0x220)) {
      FUN_00429b00(*(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174));
    }
  }
  if ((*(ushort *)(in_ECX + 0x274) & 0x100) != 0) {
    if ((0 < (int)*(uint *)(in_ECX + 0x2a8)) &&
       (*(uint *)(in_ECX + 0x2a8) < *(uint *)(in_ECX + 0x280))) {
      FUN_004086f0(in_ECX + 0x24c,0x3f800000);
      FUN_00429b00(*(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174));
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      (**(code **)(**(int **)(in_ECX + 0x2a4) + 0x20))();
    }
    *(int *)(in_ECX + 0x280) = *(int *)(in_ECX + 0x280) + 10;
  }
  if (*(char *)(in_ECX + 0x276) != '\0') {
    if ((0 < *(int *)(in_ECX + 0x2a8)) && (*(int *)(in_ECX + 0x2a8) < *(int *)(in_ECX + 0x2ac))) {
      FUN_004086f0(in_ECX + 0x24c,0x3f800000);
      FUN_00429b00(*(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174));
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      (**(code **)(**(int **)(in_ECX + 0x2a4) + 0x20))();
    }
    *(int *)(in_ECX + 0x2ac) = *(int *)(in_ECX + 0x2ac) + 10;
  }
  *(undefined1 *)(in_ECX + 0x276) = 0;
  if (0.0 < *(float *)(in_ECX + 0x290)) {
    local_2c = *(float *)(in_ECX + 0x1d0) * *(float *)(in_ECX + 0x1d0) +
               *(float *)(in_ECX + 0x1d4) * *(float *)(in_ECX + 0x1d4);
    fVar6 = (float10)FUN_00403e30(local_2c);
    local_2c = (float)fVar6;
    if (*(float *)(in_ECX + 0x290) < local_2c) {
      local_2c = *(float *)(in_ECX + 0x290) / local_2c;
      *(float *)(in_ECX + 0x1d0) = local_2c * *(float *)(in_ECX + 0x1d0);
      *(float *)(in_ECX + 0x1d4) = local_2c * *(float *)(in_ECX + 0x1d4);
    }
  }
  uVar5 = 0;
  if (*(char *)(in_ECX + 0x2b2) != '\0') {
    do {
      iVar3 = uVar5 * 0x108 + in_ECX;
      if ((*(byte *)(iVar3 + 0x2ec) & 1) != 0) {
        *(undefined4 *)(iVar3 + 0x2fc) = *(undefined4 *)(in_ECX + 0xc);
        *(undefined4 *)(iVar3 + 0x300) = *(undefined4 *)(in_ECX + 0x10);
        FUN_00432280();
      }
      bVar4 = (char)uVar5 + 1;
      uVar5 = (uint)bVar4;
    } while (bVar4 < *(byte *)(in_ECX + 0x2b2));
  }
  return;
}

