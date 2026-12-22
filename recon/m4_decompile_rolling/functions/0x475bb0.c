// rea decompile_all
// name: FUN_00475bb0
// address: 0x475bb0
// body: available
// range: 0x475bb0-0x475e9b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00475bb0(void)

{
  float fVar1;
  uint uVar2;
  uint uVar3;
  float fVar4;
  int *in_ECX;
  float10 fVar5;
  int local_18;
  
  FUN_00401450();
  *(char *)((int)in_ECX + 0x253) = *(char *)((int)in_ECX + 0x252);
  if (*(char *)((int)in_ECX + 0x252) == '\0') {
    if (6 < (uint)in_ECX[0x95]) {
      *(undefined1 *)((int)in_ECX + 0x252) = 1;
    }
  }
  else if (in_ECX[0x95] == 0) {
    *(undefined1 *)((int)in_ECX + 0x252) = 0;
  }
  fVar5 = (float10)FUN_00403e30((float)in_ECX[0x74] * (float)in_ECX[0x74] +
                                (float)in_ECX[0x75] * (float)in_ECX[0x75]);
  if ((char)in_ECX[0x8c] == '\0') {
    in_ECX[0x74] = (int)((float)in_ECX[0x74] * 0.98);
    in_ECX[0x75] = (int)((float)in_ECX[0x75] * 0.98);
    if (5.0 < (float)fVar5) {
      FUN_00476030();
    }
  }
  else {
    uVar2 = in_ECX[0x8b];
    uVar3 = in_ECX[0x91];
    if (uVar2 < uVar3) {
      fVar1 = (float)(int)uVar2;
      if ((int)uVar2 < 0) {
        fVar1 = fVar1 + 4.2949673e+09;
      }
      fVar4 = (float)(int)uVar3;
      if ((int)uVar3 < 0) {
        fVar4 = fVar4 + 4.2949673e+09;
      }
      in_ECX[0x74] = (int)((float)in_ECX[0x74] + (fVar1 * (float)in_ECX[0x8f]) / fVar4);
      in_ECX[0x75] = (int)((fVar1 * (float)in_ECX[0x90]) / fVar4 + (float)in_ECX[0x75]);
    }
    in_ECX[0x8d] = (int)(float)fVar5;
    FUN_00408640(in_ECX + 0x92,0x3f800000);
    in_ECX[0x8b] = in_ECX[0x8b] + 10;
    if ((float)in_ECX[0x8d] < 0.001) {
      if ((((uint)in_ECX[0x91] < (uint)in_ECX[0x8b]) && (*(int *)(DAT_0062f224 + 0x4b4) != 0)) &&
         ((int *)in_ECX[0x93] != (int *)0x0)) {
        (**(code **)(*(int *)in_ECX[0x93] + 4))();
        in_ECX[0x93] = 0;
      }
      if (199 < (uint)in_ECX[0x8e]) {
        (**(code **)(*in_ECX + 0xa8))();
        *(ushort *)(in_ECX + 0xc) = *(ushort *)(in_ECX + 0xc) & 0xfffe;
        return;
      }
      in_ECX[0x8e] = in_ECX[0x8e] + 10;
    }
  }
  if (15.0 <= ABS((float)in_ECX[0x74])) {
    if ((float)in_ECX[0x74] == 0.0) {
      local_18 = 0;
    }
    else if ((float)in_ECX[0x74] <= 0.0) {
      local_18 = -1;
    }
    else {
      local_18 = 1;
    }
    in_ECX[0x8a] = (int)((float)in_ECX[0x8a] - (float)local_18 * 40.0);
  }
  else {
    in_ECX[0x8a] = (int)((float)in_ECX[0x8a] - ((float)in_ECX[0x74] * 40.0) / 15.0);
  }
  fVar1 = (float)in_ECX[0x75];
  in_ECX[0x75] = (int)(fVar1 + 0.3);
  if (*(char *)((int)in_ECX + 0x251) != '\0') {
    if (((*(char *)((int)in_ECX + 0x252) == '\0') && (0.0 <= fVar1 + 0.3)) &&
       (*(char *)((int)in_ECX + 0x253) != '\0')) {
      FUN_004779e0();
      return;
    }
    if (0.001 < ABS((float)in_ECX[0x74])) {
      FUN_00477900();
      return;
    }
  }
  return;
}

