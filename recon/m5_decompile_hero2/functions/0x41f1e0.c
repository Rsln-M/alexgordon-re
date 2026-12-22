// rea decompile_all
// name: FUN_0041f1e0
// address: 0x41f1e0
// body: available
// range: 0x41f1e0-0x41f39a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f1e0(void)

{
  int iVar1;
  char cVar2;
  int unaff_ESI;
  bool bVar3;
  float10 fVar4;
  undefined4 uVar5;
  
  FUN_0040e840(unaff_ESI,1,0);
  fVar4 = (float10)FUN_0041f890(*(undefined4 *)(*(int *)(unaff_ESI + 0xef4) + 0x1e8),0);
  if ((float)ABS(fVar4) < 1.5707964) {
    if (*(int *)(unaff_ESI + 0x534) != 0) {
      *(undefined4 *)(unaff_ESI + 0x534) = 0;
      uVar5 = 0;
      goto LAB_0041f250;
    }
  }
  else if (*(int *)(unaff_ESI + 0x534) != 1) {
    *(undefined4 *)(unaff_ESI + 0x534) = 1;
    uVar5 = 1;
LAB_0041f250:
    FUN_004100c0(uVar5);
  }
  if (*(char *)(unaff_ESI + 0x28a) == '\0') {
    uVar5 = *(undefined4 *)(unaff_ESI + 0xf28);
    iVar1 = *(int *)(unaff_ESI + 0xef4);
    *(undefined1 *)(iVar1 + 0x1f8) = 0;
    *(undefined4 *)(iVar1 + 500) = uVar5;
    goto LAB_0041f35e;
  }
  bVar3 = *(char *)(unaff_ESI + 0x28e) == '\0';
  if (bVar3) {
    if (*(char *)(unaff_ESI + 0x228) == '\0') {
LAB_0041f2ba:
      bVar3 = *(char *)(unaff_ESI + 0x28e) == '\0';
      goto LAB_0041f2c0;
    }
    bVar3 = *(char *)(unaff_ESI + 0x28e) == '\0';
    if (!bVar3) goto LAB_0041f2c0;
    if (*(char *)(unaff_ESI + 0x22a) == '\0') goto LAB_0041f2ba;
    if (*(char *)(unaff_ESI + 0x28e) != '\0') goto LAB_0041f35e;
    if ('\0' < *(char *)(unaff_ESI + 0x22a)) {
      iVar1 = *(int *)(unaff_ESI + 0xef4);
      *(undefined1 *)(iVar1 + 0x1f8) = 1;
      *(float *)(iVar1 + 0x1f0) = *(float *)(iVar1 + 0x1f0) - 0.0021991148;
    }
LAB_0041f30f:
    if ((*(char *)(unaff_ESI + 0x28e) != '\0') || (-1 < *(char *)(unaff_ESI + 0x22a)))
    goto LAB_0041f35e;
  }
  else {
LAB_0041f2c0:
    if ((bVar3) && ('\0' < *(char *)(unaff_ESI + 0x228))) {
LAB_0041f2e4:
      iVar1 = *(int *)(unaff_ESI + 0xef4);
      *(undefined1 *)(iVar1 + 0x1f8) = 1;
      *(float *)(iVar1 + 0x1f0) = *(float *)(iVar1 + 0x1f0) - 0.0021991148;
    }
    else {
      if (*(char *)(unaff_ESI + 0x28e) != '\0') goto LAB_0041f35e;
      if ('\0' < *(char *)(unaff_ESI + 0x22a)) goto LAB_0041f2e4;
    }
    if (*(char *)(unaff_ESI + 0x28e) != '\0') goto LAB_0041f35e;
    if (-1 < *(char *)(unaff_ESI + 0x228)) goto LAB_0041f30f;
  }
  iVar1 = *(int *)(unaff_ESI + 0xef4);
  *(undefined1 *)(iVar1 + 0x1f8) = 1;
  *(float *)(iVar1 + 0x1f0) = *(float *)(iVar1 + 0x1f0) + 0.0021991148;
LAB_0041f35e:
  if ((*(char *)(unaff_ESI + 0x28e) == '\0') && (*(char *)(unaff_ESI + 0x22e) != '\0')) {
    FUN_00458db0();
  }
  cVar2 = FUN_0041f100();
  if (cVar2 != '\0') {
    *(undefined1 *)(unaff_ESI + 0xef0) = 0;
    *(undefined4 *)(unaff_ESI + 0xef4) = 0;
    *(undefined1 *)(unaff_ESI + 0x54d) = 0;
  }
  return;
}

