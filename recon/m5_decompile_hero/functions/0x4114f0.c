// rea decompile_all
// name: FUN_004114f0
// address: 0x4114f0
// body: available
// range: 0x4114f0-0x4115e6 inclusive
// range: 0x4115f0-0x411722 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004114f0(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *unaff_ESI;
  
  FUN_0040e740();
  unaff_ESI[0x87] = 0;
  unaff_ESI[0x88] = 0;
  unaff_ESI[0x89] = 0;
  *unaff_ESI = cKinematic::vftable;
  *(undefined2 *)(unaff_ESI + 0x86) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x21a) = 0;
  FUN_004110a0();
  *unaff_ESI = cHero::vftable;
  puVar1 = unaff_ESI + 0xa4;
  iVar2 = 0x17;
  do {
    puVar1[1] = 0;
    *(undefined2 *)((int)puVar1 + 10) = 0;
    *(undefined2 *)(puVar1 + 2) = 0;
    *(undefined2 *)((int)puVar1 + 0xe) = 0;
    *(undefined2 *)(puVar1 + 3) = 0;
    *(undefined2 *)((int)puVar1 + 0x12) = 0;
    *(undefined2 *)(puVar1 + 4) = 0;
    *(undefined2 *)((int)puVar1 + 0x16) = 0;
    *(undefined2 *)(puVar1 + 5) = 0;
    *(undefined2 *)((int)puVar1 + 2) = 0;
    *(undefined2 *)puVar1 = 0;
    puVar1 = puVar1 + 7;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  *(undefined2 *)(unaff_ESI + 0x15e) = 0;
  *(undefined1 *)(unaff_ESI + 0x16c) = 0;
  unaff_ESI[0x197] = 0;
  *(undefined2 *)(unaff_ESI + 0x1a0) = 0;
  *(undefined1 *)(unaff_ESI + 0x1ae) = 0;
  unaff_ESI[0x1d9] = 0;
  puVar1 = unaff_ESI + 0x1e2;
  iVar2 = 1;
  do {
    *(undefined2 *)puVar1 = 0;
    *(undefined1 *)(puVar1 + 0xe) = 0;
    puVar1[0x39] = 0;
    puVar1 = puVar1 + 0x42;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  puVar1 = unaff_ESI + 0x266;
  iVar2 = 1;
  do {
    *(undefined2 *)puVar1 = 0;
    *(undefined1 *)(puVar1 + 0xe) = 0;
    puVar1[0x39] = 0;
    puVar1 = puVar1 + 0x42;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  puVar1 = unaff_ESI + 0x2ea;
  iVar2 = 2;
  do {
    *(undefined2 *)puVar1 = 0;
    *(undefined1 *)(puVar1 + 0xe) = 0;
    puVar1[0x39] = 0;
    puVar1 = puVar1 + 0x42;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  unaff_ESI[0x3d1] = 0;
  unaff_ESI[0x3d2] = 0xf;
  *(undefined1 *)(unaff_ESI + 0x3cd) = 0;
  unaff_ESI[0x3d3] = 0;
  unaff_ESI[0x3d4] = 0;
  unaff_ESI[0x3dc] = 0xf;
  unaff_ESI[0x3db] = 0;
  *(undefined1 *)(unaff_ESI + 0x3d7) = 0;
  unaff_ESI[0x3dd] = 0;
  unaff_ESI[0x3de] = 0;
  unaff_ESI[0x3e6] = 0xf;
  unaff_ESI[0x3e5] = 0;
  *(undefined1 *)(unaff_ESI + 0x3e1) = 0;
  unaff_ESI[999] = 0;
  unaff_ESI[1000] = 0;
  unaff_ESI[0x3f0] = 0xf;
  unaff_ESI[0x3ef] = 0;
  *(undefined1 *)(unaff_ESI + 0x3eb) = 0;
  unaff_ESI[0x3f1] = 0;
  unaff_ESI[0x3f2] = 0;
  unaff_ESI[0x3fa] = 0xf;
  unaff_ESI[0x3f9] = 0;
  *(undefined1 *)(unaff_ESI + 0x3f5) = 0;
  unaff_ESI[0x3fb] = 0;
  unaff_ESI[0x3fc] = 0;
  unaff_ESI[0x404] = 0xf;
  unaff_ESI[0x403] = 0;
  *(undefined1 *)(unaff_ESI + 0x3ff) = 0;
  unaff_ESI[0x405] = 0;
  unaff_ESI[0x406] = 0;
  unaff_ESI[0x40e] = 0xf;
  unaff_ESI[0x40d] = 0;
  *(undefined1 *)(unaff_ESI + 0x409) = 0;
  unaff_ESI[0x40f] = 0;
  unaff_ESI[0x410] = 0;
  unaff_ESI[0x418] = 0xf;
  unaff_ESI[0x417] = 0;
  *(undefined1 *)(unaff_ESI + 0x413) = 0;
  unaff_ESI[0x419] = 0;
  unaff_ESI[0x41a] = 0;
  unaff_ESI[0x41e] = 0;
  unaff_ESI[0x41d] = 0;
  unaff_ESI[0x420] = 0;
  unaff_ESI[0x41f] = 0;
  unaff_ESI[0x87] = 0x40000000;
  return;
}

