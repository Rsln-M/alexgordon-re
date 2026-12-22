// rea decompile_all
// name: FUN_004783f0
// address: 0x4783f0
// body: available
// range: 0x4783f0-0x4786f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004783f0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  char cVar4;
  int in_ECX;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float local_18;
  undefined1 auStack_14 [16];
  
  FUN_00401450();
  if (*(int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c) == 0) {
    return;
  }
  (**(code **)(**(int **)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c) + 0x60))(&local_18);
  (**(code **)(**(int **)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c) + 0x68))
            (&fStack_24,auStack_14);
  cVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x40))();
  if (cVar4 != '\0') {
    fVar1 = fStack_2c + fStack_24;
    fVar2 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    fVar3 = fVar2 - 170.0;
    if ((NAN(fVar3) || NAN(fVar1)) || fVar3 < fVar1 == (fVar3 == fVar1)) {
      if (fVar3 < fStack_1c + fVar1) {
LAB_0047857b:
        fVar3 = fStack_28 + fStack_20;
        fVar2 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
        fVar1 = fVar2 - 170.0;
        if ((NAN(fVar1) || NAN(fVar3)) || fVar1 < fVar3 == (fVar1 == fVar3)) {
          if (fVar1 < fVar3 + local_18) goto LAB_0047867b;
        }
        else if (fVar3 < fVar2 + *(float *)(in_ECX + 0x20) + 170.0) goto LAB_0047867b;
      }
    }
    else if (fVar1 < *(float *)(in_ECX + 0x1c) + fVar2 + 170.0) goto LAB_0047857b;
  }
  cVar4 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x40))();
  if (cVar4 == '\0') {
    fStack_24 = fStack_2c + fStack_24;
    fVar1 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    fVar2 = fVar1 - 150.0;
    if ((NAN(fVar2) || NAN(fStack_24)) || fVar2 < fStack_24 == (fVar2 == fStack_24)) {
      if (fStack_1c + fStack_24 <= fVar2) goto LAB_00478534;
    }
    else if (*(float *)(in_ECX + 0x1c) + fVar1 + 150.0 <= fStack_24) goto LAB_00478534;
    fStack_20 = fStack_28 + fStack_20;
    fVar2 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
    fVar1 = fVar2 - 150.0;
    if ((NAN(fVar1) || NAN(fStack_20)) || fVar1 < fStack_20 == (fVar1 == fStack_20)) {
      if (fVar1 < fStack_20 + local_18) goto LAB_0047867b;
    }
    else if (fStack_20 < fVar2 + *(float *)(in_ECX + 0x20) + 150.0) {
LAB_0047867b:
      FUN_00496f90();
      (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x3c))(in_ECX + 0x218);
      if ((*(char *)(in_ECX + 0x1e8) == '\0') ||
         (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204))) {
        DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
        FUN_0040e840(in_ECX,0,0);
        return;
      }
      return;
    }
  }
LAB_00478534:
  if ((*(char *)(in_ECX + 0x1e8) != '\0') && (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)))
  {
    FUN_0040e840(in_ECX,1,0);
  }
  return;
}

