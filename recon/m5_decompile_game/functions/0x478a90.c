// rea decompile_all
// name: FUN_00478a90
// address: 0x478a90
// body: available
// range: 0x478a90-0x47a284 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00478a90(undefined4 *param_1)

{
  char *pcVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  void *unaff_retaddr;
  uint in_stack_00000014;
  undefined1 in_stack_00000024;
  undefined1 in_stack_00000028;
  undefined4 in_stack_0000002c;
  char *pcStack_160;
  char *local_15c;
  undefined4 local_130;
  FILE *local_12c;
  undefined4 *local_128;
  undefined4 uStack_124;
  char local_114 [248];
  uint uStack_1c;
  void *pvStack_18;
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005ea811;
  local_c = ExceptionList;
  local_10 = DAT_006245e0 ^ (uint)&local_130;
  ExceptionList = &local_c;
  local_128 = param_1;
  local_130 = in_stack_0000002c;
  local_12c = (FILE *)&pcStack_160;
  local_4 = 0;
  local_15c = (char *)((uint)local_15c & 0xffffff00);
  FUN_00403990();
  FUN_0049f320();
  local_4._0_1_ = 1;
  FUN_0047ecc0();
  local_4._0_1_ = 2;
  *param_1 = Sexy::cGame::vftable;
  param_1[0x22] = Sexy::cGame::vftable;
  param_1[0x28] = Sexy::cGame::vftable;
  local_15c = (char *)0x478b64;
  _eh_vector_constructor_iterator_
            (param_1 + 0x539,0x10,3,(_func_void_void_ptr *)&LAB_0047eb50,
             (_func_void_void_ptr *)&LAB_0047eb60);
  param_1[0x582] = 0;
  param_1[0x583] = 0;
  param_1[0x584] = 0;
  param_1[0x58e] = 0;
  param_1[0x58c] = 0;
  param_1[0x58b] = 0;
  *(undefined1 *)(param_1 + 0x58d) = 1;
  local_4 = CONCAT31(local_4._1_3_,5);
  iVar6 = 3;
  puVar3 = param_1 + 0x598;
  do {
    puVar3[6] = 0x3f800000;
    puVar3[-2] = 0;
    puVar3[5] = 0x3f800000;
    puVar3[-1] = 0;
    puVar3[7] = 0x3f800000;
    *puVar3 = 0;
    puVar3[1] = 0;
    *(undefined1 *)(puVar3 + 2) = 0;
    puVar3[3] = 0;
    puVar3[4] = 0;
    puVar3 = puVar3 + 0x17;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  if ((DAT_0062f230 != 0) && (DAT_0062f230 = 0, *(int *)(DAT_0062f224 + 0x674) != 0)) {
    FUN_004a5090();
  }
  local_12c = (FILE *)&pcStack_160;
  local_15c = (char *)((uint)local_15c & 0xffffff00);
  FUN_00403ad0();
  uVar4 = FUN_0048db00();
  local_12c = (FILE *)&pcStack_160;
  param_1[0x533] = uVar4;
  local_15c = (char *)((uint)local_15c & 0xffffff00);
  FUN_00403ad0();
  uVar4 = FUN_0048db00();
  local_12c = (FILE *)&pcStack_160;
  param_1[0x535] = uVar4;
  local_15c = (char *)((uint)local_15c & 0xffffff00);
  FUN_00403ad0();
  uVar4 = FUN_0048db00();
  param_1[0x534] = uVar4;
  *(undefined1 *)(param_1 + 0x58a) = in_stack_00000024;
  *(undefined1 *)((int)param_1 + 0x1629) = in_stack_00000028;
  FUN_0047ea90();
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  local_15c = (char *)0x478d0d;
  __snprintf(local_114,0x104,"DATA\\STORY\\story%d-%d.ini");
  if (DAT_00628b04 == 0) {
    _fopen_s(&local_12c,local_114,"rb");
    if (local_12c != (FILE *)0x0) {
      _fclose(local_12c);
      FUN_00486c00();
      (**(code **)(*(int *)param_1[0x533] + 0x34))();
      (**(code **)(*(int *)param_1[0x535] + 0x34))();
      (**(code **)(*(int *)param_1[0x534] + 0x34))();
      *(undefined1 *)(param_1 + 0x5f9) = 0;
      goto LAB_00478d92;
    }
  }
  (**(code **)(*(int *)param_1[0x534] + 0x34))();
  *(undefined1 *)(param_1 + 0x5f9) = 1;
LAB_00478d92:
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (*(int *)(DAT_0062f8c0 + 0x28) == 0) {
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
      *(undefined4 *)(DAT_0062f8c0 + 0x34) = 0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x38) = 3;
    }
  }
  DAT_0062f219 = 0;
  FUN_004101c0();
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  *(undefined1 *)((int)param_1 + 0x14ba) = *(undefined1 *)(DAT_0062f8c0 + 0x28);
  *(undefined1 *)((int)param_1 + 0x14b9) = in_stack_00000024;
  local_15c = (char *)0x478ea2;
  FUN_00486fd0();
  if ((DAT_0062f230 != 0) && (DAT_0062f230 = 0, *(int *)(DAT_0062f224 + 0x674) != 0)) {
    FUN_004a5090();
  }
  DAT_00628528 = DAT_00628528 + 1;
  *(int *)(DAT_0062b828 + 0x20) = DAT_00628528;
  FUN_004103d0();
  *(undefined4 *)(DAT_0062b828 + 0x20) = 0;
  FUN_0040e310();
  iVar6 = FUN_005c324a();
  local_10._0_1_ = 6;
  if (iVar6 == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = FUN_0047ea30();
  }
  local_10 = CONCAT31(local_10._1_3_,5);
  param_1[0x5f8] = uVar4;
  param_1[0x41] = 0;
  if (DAT_00628b04 == 0) {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    param_1[0x42] = *(undefined4 *)(DAT_0062f8c0 + 0x38);
  }
  else {
    param_1[0x42] = 3;
  }
  FUN_0047e2c0();
  if ((DAT_0062f230 != 0x5a) && (DAT_0062f230 = 0x5a, *(int *)(DAT_0062f224 + 0x674) != 0)) {
    FUN_004a5090();
  }
  if (*(char *)((int)param_1 + 0x14b9) == '\0') {
    FUN_0047f160();
  }
  else {
    FUN_0047f240();
  }
  iVar6 = 3;
  do {
    FUN_00489db0();
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_15c = "text_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x546] = _DAT_00665898;
  local_15c = "text_y";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x547] = _DAT_00665898;
  local_15c = "time_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x548] = _DAT_00665898;
  local_15c = "time_y";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x549] = _DAT_00665898;
  local_15c = "item_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x54a] = _DAT_00665898;
  local_15c = "item_y";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x54b] = _DAT_00665898;
  local_15c = "text_font";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x54c] = uVar4;
  local_15c = "time_plate_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x54d] = _DAT_00665898;
  local_15c = "time_plate_y";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x54e] = _DAT_00665898;
  local_15c = "item_plate_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x54f] = _DAT_00665898;
  local_15c = "item_plate_y";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x550] = _DAT_00665898;
  local_15c = "plate_x";
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  local_15c = "plate_y";
  param_1[0x551] = (float)_DAT_00665898;
  pcStack_160 = "condition";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  local_15c = "time_plate";
  pcStack_160 = "condition";
  param_1[0x552] = (float)_DAT_00665898;
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x553] = uVar4;
  cVar2 = FUN_0048ffd0("condition","item_plate",&DAT_00665698,0x200);
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x554] = uVar4;
  cVar2 = FUN_0048ffd0(&DAT_005ffab8,"plate_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x555] = _DAT_00665898;
  local_15c = "plate_y";
  pcStack_160 = "star";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x556] = _DAT_00665898;
  local_15c = "plate";
  pcStack_160 = "star";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x557] = uVar4;
  cVar2 = FUN_0048ffd0(&DAT_005ffab8,&DAT_005ffac8,&DAT_00665698,0x200);
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x55a] = uVar4;
  local_15c = "text_x";
  pcStack_160 = "star";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x558] = _DAT_00665898;
  local_15c = "text_y";
  pcStack_160 = "star";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x559] = _DAT_00665898;
  local_15c = "icon_x";
  pcStack_160 = "life";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x55b] = _DAT_00665898;
  local_15c = "icon_y";
  pcStack_160 = "life";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x55c] = _DAT_00665898;
  local_15c = "icon_image";
  pcStack_160 = "life";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x55d] = uVar4;
  cVar2 = FUN_0048ffd0(&DAT_005f03f4,"text_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x55e] = _DAT_00665898;
  local_15c = "text_y";
  pcStack_160 = "life";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x55f] = _DAT_00665898;
  local_15c = "text_font";
  pcStack_160 = "life";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x560] = uVar4;
  local_15c = "icon_x";
  pcStack_160 = "scores";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x561] = _DAT_00665898;
  local_15c = "icon_y";
  pcStack_160 = "scores";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x562] = _DAT_00665898;
  local_15c = "icon_image";
  pcStack_160 = "scores";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x563] = uVar4;
  cVar2 = FUN_0048ffd0("scores","text_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x564] = _DAT_00665898;
  local_15c = "text_y";
  pcStack_160 = "scores";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x565] = _DAT_00665898;
  local_15c = "text_font";
  pcStack_160 = "scores";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x566] = uVar4;
  local_15c = "x";
  pcStack_160 = "hit";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x56d] = _DAT_00665898;
  local_15c = "y";
  pcStack_160 = "hit";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x56e] = _DAT_00665898;
  local_15c = "space";
  pcStack_160 = "hit";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x56f] = _DAT_00665898;
  local_15c = "image";
  pcStack_160 = "hit";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x570] = uVar4;
  cVar2 = FUN_0048ffd0("level","icon_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x567] = _DAT_00665898;
  local_15c = "icon_y";
  pcStack_160 = "level";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x568] = _DAT_00665898;
  local_15c = "icon_image";
  pcStack_160 = "level";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x569] = uVar4;
  cVar2 = FUN_0048ffd0("level","text_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x56a] = _DAT_00665898;
  local_15c = "text_y";
  pcStack_160 = "level";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x56b] = _DAT_00665898;
  local_15c = "text_font";
  pcStack_160 = "level";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x56c] = uVar4;
  local_15c = "bar_x";
  pcStack_160 = "oxygen";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x574] = _DAT_00665898;
  local_15c = "bar_y";
  pcStack_160 = "oxygen";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x575] = _DAT_00665898;
  local_15c = "bar_image";
  pcStack_160 = "oxygen";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x576] = uVar4;
  cVar2 = FUN_0048ffd0("oxygen","back_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x571] = _DAT_00665898;
  local_15c = "back_y";
  pcStack_160 = "oxygen";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x572] = _DAT_00665898;
  local_15c = "back_image";
  pcStack_160 = "oxygen";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x573] = uVar4;
  cVar2 = FUN_0048ffd0("bonus",&DAT_005fef54,&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5eb] = _DAT_00665898;
  local_15c = "y";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5ec] = _DAT_00665898;
  local_15c = "step";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5ed] = _DAT_00665898;
  local_15c = "plate_x";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5ee] = _DAT_00665898;
  local_15c = "plate_y";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5ef] = _DAT_00665898;
  local_15c = "plate_image";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  pcVar1 = &DAT_00665698;
  do {
    pcVar5 = pcVar1;
    pcVar1 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  FUN_00403ad0(&DAT_00665698,pcVar5 + -0x665698);
  uVar4 = FUN_0048ac50();
  param_1[0x5f0] = uVar4;
  cVar2 = FUN_0048ffd0("bonus","font_x",&local_130,10);
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f1] = _DAT_00665898;
  local_15c = "font_y";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f2] = _DAT_00665898;
  local_15c = "font";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    DAT_00665698 = 0;
  }
  iVar6 = FUN_00481540();
  if (iVar6 == 0x8f) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(&PTR_DAT_006282e8)[iVar6];
  }
  param_1[0x5f3] = uVar4;
  local_15c = "icon_x";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f4] = _DAT_00665898;
  local_15c = "icon_y";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f5] = _DAT_00665898;
  local_15c = "icon_sx";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f6] = _DAT_00665898;
  local_15c = "icon_sy";
  pcStack_160 = "bonus";
  cVar2 = FUN_0048ffd0();
  if (cVar2 == '\0') {
    _DAT_00665898 = 0;
  }
  else {
    _DAT_00665898 = _atol((char *)&local_130);
  }
  param_1[0x5f7] = _DAT_00665898;
  param_1[0x58b] = 4;
  param_1[0x58e] = 0;
  uVar4 = thunk_FUN_005c324a();
  param_1[0x58c] = uVar4;
  *(undefined1 *)(param_1 + 0x58d) = 1;
  local_130 = 0xe;
  local_12c = (FILE *)0xf;
  local_128 = (undefined4 *)0x10;
  uStack_124 = 0x11;
  uVar7 = 0;
  do {
    local_15c = (char *)(param_1 + 0x5ee);
    pcStack_160 = (char *)(param_1 + 0x5f4);
    FUN_0047e960();
    uVar7 = uVar7 + 1;
  } while (uVar7 < 4);
  FUN_0047a2b0();
  if (param_1[0x3f] != 0) {
    FUN_0041c160();
  }
  FUN_00410590();
  param_1[0x536] = 0;
  param_1[0x537] = 0;
  bVar8 = DAT_0062f230 != 100;
  *(undefined1 *)(param_1 + 0x538) = 0;
  *(undefined1 *)((int)param_1 + 0x14e1) = 0;
  param_1[0x545] = 0;
  *(undefined1 *)(param_1 + 0x588) = 0;
  param_1[0x589] = 0;
  if ((bVar8) && (DAT_0062f230 = 100, *(int *)(DAT_0062f224 + 0x674) != 0)) {
    FUN_004a5090();
  }
  if (0xf < in_stack_00000014) {
    _free(unaff_retaddr);
  }
  ExceptionList = pvStack_18;
  __security_check_cookie(uStack_1c ^ (uint)(local_114 + -0x28));
  return;
}

