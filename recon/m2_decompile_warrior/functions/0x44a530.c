// rea decompile_all
// name: FUN_0044a530
// address: 0x44a530
// body: available
// range: 0x44a530-0x44a6e0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a530(void)

{
  char *pcVar1;
  int iVar2;
  int *in_ECX;
  char *pcVar3;
  
  FUN_004404f0();
  *(byte *)((int)in_ECX + 0x2b9) = *(byte *)(in_ECX[0xb] + 6) & 0x80;
  switch((char)in_ECX[0x93]) {
  case '\0':
    (**(code **)(*in_ECX + 0xc0))("w_dog","data\\objects\\dog\\dog.ini");
    FUN_00410000(0x3f99999a);
    goto switchD_0044a558_default;
  case '\x01':
    pcVar3 = "data\\objects\\panda\\panda.ini";
    pcVar1 = "w_panda";
    break;
  case '\x02':
    (**(code **)(*in_ECX + 0xc0))("w_hiena","data\\objects\\hiena\\hiena.ini");
    FUN_00410000(0x3fa66666);
    goto switchD_0044a558_default;
  case '\x03':
    pcVar3 = "data\\objects\\archer\\archer.ini";
    pcVar1 = "w_archer";
    break;
  case '\x04':
    pcVar3 = "data\\objects\\hippo\\hippo.ini";
    pcVar1 = "w_hippo";
    break;
  case '\x05':
    pcVar3 = "data\\objects\\beaver\\beaver.ini";
    pcVar1 = "w_beaver";
    break;
  case '\x06':
    pcVar3 = "data\\objects\\hedgehog\\hedgehog.ini";
    pcVar1 = "w_hedgehog";
    break;
  case '\a':
    pcVar3 = "data\\objects\\turtle\\turtle.ini";
    pcVar1 = "w_turtle";
    break;
  case '\b':
    pcVar3 = "data\\objects\\bars\\bars.ini";
    pcVar1 = "w_jaguar";
    break;
  default:
    goto switchD_0044a558_default;
  }
  (**(code **)(*in_ECX + 0xc0))(pcVar1,pcVar3);
switchD_0044a558_default:
  FUN_0040e940(in_ECX);
  iVar2 = in_ECX[0xb6];
  FUN_00403990(iVar2 + 0x328,0,0xffffffff);
  in_ECX[0x9c] = *(int *)(iVar2 + 0x344);
  in_ECX[0x9d] = *(int *)(iVar2 + 0x348);
  in_ECX[0x9e] = *(int *)(iVar2 + 0x34c);
  iVar2 = in_ECX[0xb6];
  FUN_00403990(iVar2 + 0x350,0,0xffffffff);
  in_ECX[0xa6] = *(int *)(iVar2 + 0x36c);
  in_ECX[0xa7] = *(int *)(iVar2 + 0x370);
  in_ECX[0xa8] = *(int *)(iVar2 + 0x374);
  if ((char)in_ECX[0x93] == '\x06') {
    iVar2 = in_ECX[0xb6];
    if (*(uint *)(iVar2 + 0x368) < 0x10) {
      pcVar1 = (char *)(iVar2 + 0x354);
    }
    else {
      pcVar1 = *(char **)(iVar2 + 0x354);
    }
    if (*pcVar1 != '\0') {
      iVar2 = FUN_004969f0(DAT_0062f24c,pcVar1);
      if (iVar2 == 0) {
        in_ECX[0xa9] = 0;
        return;
      }
      iVar2 = FUN_004967f0();
      in_ECX[0xa9] = iVar2;
      return;
    }
    in_ECX[0xa9] = 0;
  }
  return;
}

