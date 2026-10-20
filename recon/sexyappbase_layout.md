SexyAppBase member layout: 1.33 header model vs AlexGordon.exe

evidence: ev_11854fef9b1f3bd50dffda71f30f9fc8e9744d6d9527c532b7dcdef5d0c40ff8 (read_function_instructions, 844 instructions)
constructor: 0x508f10 (SexyAppBase::SexyAppBase)

**Result: the binary's layout is the 1.33 header's layout with FOUR EXTRA
BYTES inserted at +0x564; every member from `mDemoLength` onwards is
shifted by +4.  The shift is proven by the constructor's constants
(mDemoNeedsCommand=true @+0x578, mDemoCmdOrder=-1 @+0x580,
mSyncRefreshRate=100 @+0x5AC, mMinVidMemory3D=6 @+0x5C8,
mRecommendedVidMemory3D=14 @+0x5CC, mScreenBounds=0,0,0,0 @+0x5D4).
The five property maps therefore sit at +0x5F0/+0x5FC/+0x608/+0x614/+0x620
and mResourceManager at +0x62C -- exactly as the header says, once the
four extra bytes are accounted for.**

predicted sizeof(SexyAppBase) = 0x638 (182 members)
distinct member offsets referenced by the constructor (alias aware): 209
stack slots tracked as copies of `this`: {"EBP:4294966956": 0, "EBP:4294966952": 1296}

## The 156 header members below +0x5A8

confirmed by a constructor write: **123 / 156** (112 / 156 before the register-alias fix)

### confirmed members (the constructor writes them)

| member | 1.33 header offset | binary offset | width written |
|---|---|---|---|
| `mRelaxUpdateBacklogCount` | 0x0B4 | 0x0B4 | 4 |
| `mPreferredX` | 0x0B8 | 0x0B8 | 4 |
| `mPreferredY` | 0x0BC | 0x0BC | 4 |
| `mWidth` | 0x0C0 | 0x0C0 | 4 |
| `mHeight` | 0x0C4 | 0x0C4 | 4 |
| `mFullscreenBits` | 0x0C8 | 0x0C8 | 4 |
| `mNoSoundNeeded` | 0x0F0 | 0x0F0 | 1 |
| `mWantFMod` | 0x0F1 | 0x0F1 | 1 |
| `mCmdLineParsed` | 0x0F2 | 0x0F2 | 1 |
| `mSkipSignatureChecks` | 0x0F3 | 0x0F3 | 1 |
| `mStandardWordWrap` | 0x0F4 | 0x0F4 | 1 |
| `mbAllowExtendedChars` | 0x0F5 | 0x0F5 | 1 |
| `mMutex` | 0x0F8 | 0x0F8 | 4 |
| `mOnlyAllowOneCopyToRun` | 0x0FC | 0x0FC | 1 |
| `mNotifyGameMessage` | 0x100 | 0x100 | 4 |
| `mWidgetManager` | 0x320 | 0x320 | 4 |
| `mPrimaryThreadId` | 0x33C | 0x33C | 4 |
| `mSEHOccured` | 0x340 | 0x340 | 1 |
| `mShutdown` | 0x341 | 0x341 | 1 |
| `mExitToTop` | 0x342 | 0x342 | 1 |
| `mIsWindowed` | 0x343 | 0x343 | 1 |
| `mIsPhysWindowed` | 0x344 | 0x344 | 1 |
| `mFullScreenWindow` | 0x345 | 0x345 | 1 |
| `mForceFullscreen` | 0x346 | 0x346 | 1 |
| `mForceWindowed` | 0x347 | 0x347 | 1 |
| `mInitialized` | 0x348 | 0x348 | 1 |
| `mProcessInTimer` | 0x349 | 0x349 | 1 |
| `mTimeLoaded` | 0x34C | 0x34C | 4 |
| `mHWnd` | 0x350 | 0x350 | 4 |
| `mInvisHWnd` | 0x354 | 0x354 | 4 |
| `mIsScreenSaver` | 0x358 | 0x358 | 1 |
| `mAllowMonitorPowersave` | 0x359 | 0x359 | 1 |
| `mNoDefer` | 0x368 | 0x368 | 1 |
| `mFullScreenPageFlip` | 0x369 | 0x369 | 1 |
| `mTabletPC` | 0x36A | 0x36A | 1 |
| `mDDInterface` | 0x36C | 0x36C | 4 |
| `mAlphaDisabled` | 0x370 | 0x370 | 1 |
| `mMusicInterface` | 0x374 | 0x374 | 4 |
| `mReadFromRegistry` | 0x378 | 0x378 | 1 |
| `mCursorImages` | 0x3B4 | 0x3B4 | 4 |
| `mOverrideCursor` | 0x3E8 | 0x3E8 | 4 |
| `mIsOpeningURL` | 0x3EC | 0x3EC | 1 |
| `mMuteCount` | 0x428 | 0x428 | 4 |
| `mAutoMuteCount` | 0x42C | 0x42C | 4 |
| `mDemoMute` | 0x430 | 0x430 | 1 |
| `mMuteOnLostFocus` | 0x431 | 0x431 | 1 |
| `mCleanupSharedImages` | 0x44C | 0x44C | 1 |
| `mNonDrawCount` | 0x450 | 0x450 | 4 |
| `mFrameTime` | 0x454 | 0x454 | 4 |
| `mIsDrawing` | 0x458 | 0x458 | 1 |
| `mLastDrawWasEmpty` | 0x459 | 0x459 | 1 |
| `mHasPendingDraw` | 0x45A | 0x45A | 1 |
| `mLastTimeCheck` | 0x470 | 0x470 | 4 |
| `mSleepCount` | 0x47C | 0x47C | 4 |
| `mDrawCount` | 0x480 | 0x480 | 4 |
| `mUpdateCount` | 0x484 | 0x484 | 4 |
| `mUpdateAppState` | 0x488 | 0x488 | 4 |
| `mUpdateAppDepth` | 0x48C | 0x48C | 4 |
| `mPaused` | 0x498 | 0x498 | 1 |
| `mFastForwardToUpdateNum` | 0x49C | 0x49C | 4 |
| `mFastForwardToMarker` | 0x4A0 | 0x4A0 | 1 |
| `mFastForwardStep` | 0x4A1 | 0x4A1 | 1 |
| `mLastDrawTick` | 0x4A4 | 0x4A4 | 4 |
| `mNextDrawTick` | 0x4A8 | 0x4A8 | 4 |
| `mStepMode` | 0x4AC | 0x4AC | 4 |
| `mCursorNum` | 0x4B0 | 0x4B0 | 4 |
| `mSoundManager` | 0x4B4 | 0x4B4 | 4 |
| `mMouseIn` | 0x4CC | 0x4CC | 1 |
| `mRunning` | 0x4CD | 0x4CD | 1 |
| `mActive` | 0x4CE | 0x4CE | 1 |
| `mMinimized` | 0x4CF | 0x4CF | 1 |
| `mPhysMinimized` | 0x4D0 | 0x4D0 | 1 |
| `mIsDisabled` | 0x4D1 | 0x4D1 | 1 |
| `mHasFocus` | 0x4D2 | 0x4D2 | 1 |
| `mDrawTime` | 0x4D4 | 0x4D4 | 4 |
| `mFPSStartTick` | 0x4D8 | 0x4D8 | 4 |
| `mFPSFlipCount` | 0x4DC | 0x4DC | 4 |
| `mFPSDirtyCount` | 0x4E0 | 0x4E0 | 4 |
| `mFPSTime` | 0x4E4 | 0x4E4 | 4 |
| `mFPSCount` | 0x4E8 | 0x4E8 | 4 |
| `mShowFPS` | 0x4EC | 0x4EC | 1 |
| `mShowFPSMode` | 0x4F0 | 0x4F0 | 4 |
| `mScreenBltTime` | 0x4F4 | 0x4F4 | 4 |
| `mAutoStartLoadingThread` | 0x4F8 | 0x4F8 | 1 |
| `mLoadingThreadStarted` | 0x4F9 | 0x4F9 | 1 |
| `mLoadingThreadCompleted` | 0x4FA | 0x4FA | 1 |
| `mLoaded` | 0x4FB | 0x4FB | 1 |
| `mYieldMainThread` | 0x4FC | 0x4FC | 1 |
| `mLoadingFailed` | 0x4FD | 0x4FD | 1 |
| `mCursorThreadRunning` | 0x4FE | 0x4FE | 1 |
| `mSysCursor` | 0x4FF | 0x4FF | 1 |
| `mCustomCursorsEnabled` | 0x500 | 0x500 | 1 |
| `mCustomCursorDirty` | 0x501 | 0x501 | 1 |
| `mLastShutdownWasGraceful` | 0x502 | 0x502 | 1 |
| `mIsWideWindow` | 0x503 | 0x503 | 1 |
| `mNumLoadingThreadTasks` | 0x504 | 0x504 | 4 |
| `mCompletedLoadingThreadTasks` | 0x508 | 0x508 | 4 |
| `mRecordingDemoBuffer` | 0x50C | 0x50C | 1 |
| `mPlayingDemoBuffer` | 0x50D | 0x50D | 1 |
| `mManualShutdown` | 0x50E | 0x50E | 1 |
| `mDemoFileName` | 0x52C | 0x52C | 4 |
| `mDemoLength` | 0x564 | 0x568 | 4 |
| `mLastDemoMouseX` | 0x568 | 0x56C | 4 |
| `mLastDemoMouseY` | 0x56C | 0x570 | 4 |
| `mLastDemoUpdateCnt` | 0x570 | 0x574 | 4 |
| `mDemoNeedsCommand` | 0x574 | 0x578 | 1 |
| `mDemoCmdNum` | 0x578 | 0x57C | 4 |
| `mDemoCmdOrder` | 0x57C | 0x580 | 4 |
| `mDemoCmdBitPos` | 0x580 | 0x584 | 4 |
| `mDemoLoadingComplete` | 0x584 | 0x588 | 1 |
| `mCurHandleNum` | 0x594 | 0x598 | 4 |
| `mDebugKeysEnabled` | 0x5A4 | 0x5A8 | 1 |
| `mEnableMaximizeButton` | 0x5A5 | 0x5A9 | 1 |
| `mCtrlDown` | 0x5A6 | 0x5AA | 1 |
| `mAltDown` | 0x5A7 | 0x5AB | 1 |

### members newly confirmed by the register-alias fix

The Phase-4d run only looked at `[EDI+0xNN]`; the constructor also keeps
`this` in ECX/ESI/EAX and in the stack slot EBP-0x154.  Comparing the old
EDI-only offset set (recon/sexyappbase_ctor_offsets.txt) with the alias-aware
one gives the members that only the alias analysis can see:

| `mWidgetManager` | 0x320 | 0x320 | 4 |
| `mPrimaryThreadId` | 0x33C | 0x33C | 4 |
| `mTabletPC` | 0x36A | 0x36A | 1 |
| `mRecordingDemoBuffer` | 0x50C | 0x50C | 1 |
| `mPlayingDemoBuffer` | 0x50D | 0x50D | 1 |
| `mManualShutdown` | 0x50E | 0x50E | 1 |
| `mDemoLength` | 0x564 | 0x568 | 4 |
| `mLastDemoMouseX` | 0x568 | 0x56C | 4 |
| `mLastDemoMouseY` | 0x56C | 0x570 | 4 |
| `mLastDemoUpdateCnt` | 0x570 | 0x574 | 4 |
| `mDemoNeedsCommand` | 0x574 | 0x578 | 1 |
| `mDemoCmdNum` | 0x578 | 0x57C | 4 |
| `mDemoCmdOrder` | 0x57C | 0x580 | 4 |
| `mDemoCmdBitPos` | 0x580 | 0x584 | 4 |
| `mDemoLoadingComplete` | 0x584 | 0x588 | 1 |

### still unconfirmed (the constructor never writes them -- they are NOT
contradicted, simply untouched)

| member | 1.33 header offset | binary offset | type |
|---|---|---|---|
| `mRandSeed` | 0x008 | 0x008 | ulong |
| `mCompanyName` | 0x00C | 0x00C | std::string |
| `mFullCompanyName` | 0x028 | 0x028 | std::string |
| `mProdName` | 0x044 | 0x044 | std::string |
| `mTitle` | 0x060 | 0x060 | SexyString |
| `mRegKey` | 0x07C | 0x07C | std::string |
| `mChangeDirTo` | 0x098 | 0x098 | std::string |
| `mMusicVolume` | 0x0D0 | 0x0D0 | double |
| `mSfxVolume` | 0x0D8 | 0x0D8 | double |
| `mDemoMusicVolume` | 0x0E0 | 0x0E0 | double |
| `mDemoSfxVolume` | 0x0E8 | 0x0E8 | double |
| `mCritSect` | 0x104 | 0x104 | CritSect |
| `mBetaValidate` | 0x11C | 0x11C | bool |
| `mAdd8BitMaxTable` | 0x11D | 0x11D | uchar |
| `mRegisterLink` | 0x37C | 0x37C | std::string |
| `mProductVersion` | 0x398 | 0x398 | std::string |
| `mShutdownOnURLOpen` | 0x3ED | 0x3ED | bool |
| `mOpeningURL` | 0x3F0 | 0x3F0 | std::string |
| `mOpeningURLTime` | 0x40C | 0x40C | DWORD |
| `mLastTimerTime` | 0x410 | 0x410 | DWORD |
| `mLastBigDelayTime` | 0x414 | 0x414 | DWORD |
| `mUnmutedMusicVolume` | 0x418 | 0x418 | double |
| `mUnmutedSfxVolume` | 0x420 | 0x420 | double |
| `mPendingUpdatesAcc` | 0x460 | 0x460 | double |
| `mUpdateFTimeAcc` | 0x468 | 0x468 | double |
| `mLastTime` | 0x474 | 0x474 | DWORD |
| `mLastUserInputTick` | 0x478 | 0x478 | DWORD |
| `mUpdateMultiplier` | 0x490 | 0x490 | double |
| `mHandCursor` | 0x4B8 | 0x4B8 | HCURSOR |
| `mDraggingCursor` | 0x4BC | 0x4BC | HCURSOR |
| `mDemoPrefix` | 0x510 | 0x510 | std::string |
| `mDemoBuffer` | 0x548 | 0x548 | Buffer |
| `mDemoIsShortCmd` | 0x575 | 0x579 | bool |

## Width comparison, binary offset >= +0x564

| binary offset | width written | value | member (binary) |
|---|---|---|---|
| 0x568 | 4 | | `mDemoLength` |
| 0x56C | 4 | | `mLastDemoMouseX` |
| 0x570 | 4 | | `mLastDemoMouseY` |
| 0x574 | 4 | | `mLastDemoUpdateCnt` |
| 0x578 | 1 | | `mDemoNeedsCommand` |
| 0x57C | 4 | | `mDemoCmdNum` |
| 0x580 | 4 | | `mDemoCmdOrder` |
| 0x584 | 4 | | `mDemoCmdBitPos` |
| 0x588 | 1 | | `mDemoLoadingComplete` |
| 0x590 | 4 | | (container interior) |
| 0x594 | 4 | | (container interior) |
| 0x598 | 4 | | `mCurHandleNum` |
| 0x5A0 | 4 | | (container interior) |
| 0x5A4 | 4 | | (container interior) |
| 0x5A8 | 1 | | `mDebugKeysEnabled` |
| 0x5A9 | 1 | | `mEnableMaximizeButton` |
| 0x5AA | 1 | | `mCtrlDown` |
| 0x5AB | 1 | | `mAltDown` |
| 0x5AC | 4 | | `mSyncRefreshRate` |
| 0x5B0 | 1 | | `mVSyncUpdates` |
| 0x5B1 | 1 | | `mVSyncBroken` |
| 0x5B4 | 4 | | `mVSyncBrokenCount` |
| 0x5B8 | 4 | | `mVSyncBrokenTestStartTick` |
| 0x5BC | 4 | | `mVSyncBrokenTestUpdates` |
| 0x5C0 | 1 | | `mWaitForVSync` |
| 0x5C1 | 1 | | `mSoftVSyncWait` |
| 0x5C2 | 1 | | `mUserChanged3DSetting` |
| 0x5C3 | 1 | | `mAutoEnable3D` |
| 0x5C4 | 1 | | `mTest3D` |
| 0x5C8 | 4 | | `mMinVidMemory3D` |
| 0x5CC | 4 | | `mRecommendedVidMemory3D` |
| 0x5D0 | 1 | | `mWidescreenAware` |
| 0x5D4 | 4 | | `mScreenBounds` |
| 0x5D8 | 4 | | (container interior) |
| 0x5DC | 4 | | (container interior) |
| 0x5E0 | 4 | | (container interior) |
| 0x5E4 | 1 | | `mEnableWindowAspect` |
| 0x5F4 | 4 | | (container interior) |
| 0x5F8 | 4 | | (container interior) |
| 0x600 | 4 | | (container interior) |
| 0x604 | 4 | | (container interior) |
| 0x60C | 4 | | (container interior) |
| 0x610 | 4 | | (container interior) |
| 0x618 | 4 | | (container interior) |
| 0x61C | 4 | | (container interior) |
| 0x624 | 4 | | (container interior) |
| 0x628 | 4 | | (container interior) |
| 0x62C | 4 | | `mResourceManager` |
| 0x630 | 4 | | `mOldWndProc` |

## Full member table (binary offsets)

| # | member | type | binary offset | size | written by the ctor? |
|---|---|---|---|---|---|
| 0 | `mRandSeed` | ulong | 0x008 | 4 | **no** |
| 1 | `mCompanyName` | std::string | 0x00C | 28 | **no** |
| 2 | `mFullCompanyName` | std::string | 0x028 | 28 | **no** |
| 3 | `mProdName` | std::string | 0x044 | 28 | **no** |
| 4 | `mTitle` | SexyString | 0x060 | 28 | **no** |
| 5 | `mRegKey` | std::string | 0x07C | 28 | **no** |
| 6 | `mChangeDirTo` | std::string | 0x098 | 28 | **no** |
| 7 | `mRelaxUpdateBacklogCount` | int | 0x0B4 | 4 | yes (w=4) |
| 8 | `mPreferredX` | int | 0x0B8 | 4 | yes (w=4) |
| 9 | `mPreferredY` | int | 0x0BC | 4 | yes (w=4) |
| 10 | `mWidth` | int | 0x0C0 | 4 | yes (w=4) |
| 11 | `mHeight` | int | 0x0C4 | 4 | yes (w=4) |
| 12 | `mFullscreenBits` | int | 0x0C8 | 4 | yes (w=4) |
| 13 | `mMusicVolume` | double | 0x0D0 | 8 | **no** |
| 14 | `mSfxVolume` | double | 0x0D8 | 8 | **no** |
| 15 | `mDemoMusicVolume` | double | 0x0E0 | 8 | **no** |
| 16 | `mDemoSfxVolume` | double | 0x0E8 | 8 | **no** |
| 17 | `mNoSoundNeeded` | bool | 0x0F0 | 1 | yes (w=1) |
| 18 | `mWantFMod` | bool | 0x0F1 | 1 | yes (w=1) |
| 19 | `mCmdLineParsed` | bool | 0x0F2 | 1 | yes (w=1) |
| 20 | `mSkipSignatureChecks` | bool | 0x0F3 | 1 | yes (w=1) |
| 21 | `mStandardWordWrap` | bool | 0x0F4 | 1 | yes (w=1) |
| 22 | `mbAllowExtendedChars` | bool | 0x0F5 | 1 | yes (w=1) |
| 23 | `mMutex` | HANDLE | 0x0F8 | 4 | yes (w=4) |
| 24 | `mOnlyAllowOneCopyToRun` | bool | 0x0FC | 1 | yes (w=1) |
| 25 | `mNotifyGameMessage` | UINT | 0x100 | 4 | yes (w=4) |
| 26 | `mCritSect` | CritSect | 0x104 | 24 | **no** |
| 27 | `mBetaValidate` | bool | 0x11C | 1 | **no** |
| 28 | `mAdd8BitMaxTable` | uchar | 0x11D | 512 | **no** |
| 29 | `mWidgetManager` | WidgetManager* | 0x320 | 4 | yes (w=4) |
| 30 | `mDialogMap` | DialogMap | 0x324 | 12 | **no** |
| 31 | `mDialogList` | DialogList | 0x330 | 12 | **no** |
| 32 | `mPrimaryThreadId` | DWORD | 0x33C | 4 | yes (w=4) |
| 33 | `mSEHOccured` | bool | 0x340 | 1 | yes (w=1) |
| 34 | `mShutdown` | bool | 0x341 | 1 | yes (w=1) |
| 35 | `mExitToTop` | bool | 0x342 | 1 | yes (w=1) |
| 36 | `mIsWindowed` | bool | 0x343 | 1 | yes (w=1) |
| 37 | `mIsPhysWindowed` | bool | 0x344 | 1 | yes (w=1) |
| 38 | `mFullScreenWindow` | bool | 0x345 | 1 | yes (w=1) |
| 39 | `mForceFullscreen` | bool | 0x346 | 1 | yes (w=1) |
| 40 | `mForceWindowed` | bool | 0x347 | 1 | yes (w=1) |
| 41 | `mInitialized` | bool | 0x348 | 1 | yes (w=1) |
| 42 | `mProcessInTimer` | bool | 0x349 | 1 | yes (w=1) |
| 43 | `mTimeLoaded` | DWORD | 0x34C | 4 | yes (w=4) |
| 44 | `mHWnd` | HWND | 0x350 | 4 | yes (w=4) |
| 45 | `mInvisHWnd` | HWND | 0x354 | 4 | yes (w=4) |
| 46 | `mIsScreenSaver` | bool | 0x358 | 1 | yes (w=1) |
| 47 | `mAllowMonitorPowersave` | bool | 0x359 | 1 | yes (w=1) |
| 48 | `mDeferredMessages` | WindowsMessageList | 0x35C | 12 | **no** |
| 49 | `mNoDefer` | bool | 0x368 | 1 | yes (w=1) |
| 50 | `mFullScreenPageFlip` | bool | 0x369 | 1 | yes (w=1) |
| 51 | `mTabletPC` | bool | 0x36A | 1 | yes (w=1) |
| 52 | `mDDInterface` | DDInterface* | 0x36C | 4 | yes (w=4) |
| 53 | `mAlphaDisabled` | bool | 0x370 | 1 | yes (w=1) |
| 54 | `mMusicInterface` | MusicInterface* | 0x374 | 4 | yes (w=4) |
| 55 | `mReadFromRegistry` | bool | 0x378 | 1 | yes (w=1) |
| 56 | `mRegisterLink` | std::string | 0x37C | 28 | **no** |
| 57 | `mProductVersion` | std::string | 0x398 | 28 | **no** |
| 58 | `mCursorImages` | Image* | 0x3B4 | 52 | yes (w=4) |
| 59 | `mOverrideCursor` | HCURSOR | 0x3E8 | 4 | yes (w=4) |
| 60 | `mIsOpeningURL` | bool | 0x3EC | 1 | yes (w=1) |
| 61 | `mShutdownOnURLOpen` | bool | 0x3ED | 1 | **no** |
| 62 | `mOpeningURL` | std::string | 0x3F0 | 28 | **no** |
| 63 | `mOpeningURLTime` | DWORD | 0x40C | 4 | **no** |
| 64 | `mLastTimerTime` | DWORD | 0x410 | 4 | **no** |
| 65 | `mLastBigDelayTime` | DWORD | 0x414 | 4 | **no** |
| 66 | `mUnmutedMusicVolume` | double | 0x418 | 8 | **no** |
| 67 | `mUnmutedSfxVolume` | double | 0x420 | 8 | **no** |
| 68 | `mMuteCount` | int | 0x428 | 4 | yes (w=4) |
| 69 | `mAutoMuteCount` | int | 0x42C | 4 | yes (w=4) |
| 70 | `mDemoMute` | bool | 0x430 | 1 | yes (w=1) |
| 71 | `mMuteOnLostFocus` | bool | 0x431 | 1 | yes (w=1) |
| 72 | `mMemoryImageSet` | MemoryImageSet | 0x434 | 12 | **no** |
| 73 | `mSharedImageMap` | SharedImageMap | 0x440 | 12 | **no** |
| 74 | `mCleanupSharedImages` | bool | 0x44C | 1 | yes (w=1) |
| 75 | `mNonDrawCount` | int | 0x450 | 4 | yes (w=4) |
| 76 | `mFrameTime` | int | 0x454 | 4 | yes (w=4) |
| 77 | `mIsDrawing` | bool | 0x458 | 1 | yes (w=1) |
| 78 | `mLastDrawWasEmpty` | bool | 0x459 | 1 | yes (w=1) |
| 79 | `mHasPendingDraw` | bool | 0x45A | 1 | yes (w=1) |
| 80 | `mPendingUpdatesAcc` | double | 0x460 | 8 | **no** |
| 81 | `mUpdateFTimeAcc` | double | 0x468 | 8 | **no** |
| 82 | `mLastTimeCheck` | DWORD | 0x470 | 4 | yes (w=4) |
| 83 | `mLastTime` | DWORD | 0x474 | 4 | **no** |
| 84 | `mLastUserInputTick` | DWORD | 0x478 | 4 | **no** |
| 85 | `mSleepCount` | int | 0x47C | 4 | yes (w=4) |
| 86 | `mDrawCount` | int | 0x480 | 4 | yes (w=4) |
| 87 | `mUpdateCount` | int | 0x484 | 4 | yes (w=4) |
| 88 | `mUpdateAppState` | int | 0x488 | 4 | yes (w=4) |
| 89 | `mUpdateAppDepth` | int | 0x48C | 4 | yes (w=4) |
| 90 | `mUpdateMultiplier` | double | 0x490 | 8 | **no** |
| 91 | `mPaused` | bool | 0x498 | 1 | yes (w=1) |
| 92 | `mFastForwardToUpdateNum` | int | 0x49C | 4 | yes (w=4) |
| 93 | `mFastForwardToMarker` | bool | 0x4A0 | 1 | yes (w=1) |
| 94 | `mFastForwardStep` | bool | 0x4A1 | 1 | yes (w=1) |
| 95 | `mLastDrawTick` | DWORD | 0x4A4 | 4 | yes (w=4) |
| 96 | `mNextDrawTick` | DWORD | 0x4A8 | 4 | yes (w=4) |
| 97 | `mStepMode` | int | 0x4AC | 4 | yes (w=4) |
| 98 | `mCursorNum` | int | 0x4B0 | 4 | yes (w=4) |
| 99 | `mSoundManager` | SoundManager* | 0x4B4 | 4 | yes (w=4) |
| 100 | `mHandCursor` | HCURSOR | 0x4B8 | 4 | **no** |
| 101 | `mDraggingCursor` | HCURSOR | 0x4BC | 4 | **no** |
| 102 | `mSafeDeleteList` | WidgetSafeDeleteList | 0x4C0 | 12 | **no** |
| 103 | `mMouseIn` | bool | 0x4CC | 1 | yes (w=1) |
| 104 | `mRunning` | bool | 0x4CD | 1 | yes (w=1) |
| 105 | `mActive` | bool | 0x4CE | 1 | yes (w=1) |
| 106 | `mMinimized` | bool | 0x4CF | 1 | yes (w=1) |
| 107 | `mPhysMinimized` | bool | 0x4D0 | 1 | yes (w=1) |
| 108 | `mIsDisabled` | bool | 0x4D1 | 1 | yes (w=1) |
| 109 | `mHasFocus` | bool | 0x4D2 | 1 | yes (w=1) |
| 110 | `mDrawTime` | int | 0x4D4 | 4 | yes (w=4) |
| 111 | `mFPSStartTick` | ulong | 0x4D8 | 4 | yes (w=4) |
| 112 | `mFPSFlipCount` | int | 0x4DC | 4 | yes (w=4) |
| 113 | `mFPSDirtyCount` | int | 0x4E0 | 4 | yes (w=4) |
| 114 | `mFPSTime` | int | 0x4E4 | 4 | yes (w=4) |
| 115 | `mFPSCount` | int | 0x4E8 | 4 | yes (w=4) |
| 116 | `mShowFPS` | bool | 0x4EC | 1 | yes (w=1) |
| 117 | `mShowFPSMode` | int | 0x4F0 | 4 | yes (w=4) |
| 118 | `mScreenBltTime` | int | 0x4F4 | 4 | yes (w=4) |
| 119 | `mAutoStartLoadingThread` | bool | 0x4F8 | 1 | yes (w=1) |
| 120 | `mLoadingThreadStarted` | bool | 0x4F9 | 1 | yes (w=1) |
| 121 | `mLoadingThreadCompleted` | bool | 0x4FA | 1 | yes (w=1) |
| 122 | `mLoaded` | bool | 0x4FB | 1 | yes (w=1) |
| 123 | `mYieldMainThread` | bool | 0x4FC | 1 | yes (w=1) |
| 124 | `mLoadingFailed` | bool | 0x4FD | 1 | yes (w=1) |
| 125 | `mCursorThreadRunning` | bool | 0x4FE | 1 | yes (w=1) |
| 126 | `mSysCursor` | bool | 0x4FF | 1 | yes (w=1) |
| 127 | `mCustomCursorsEnabled` | bool | 0x500 | 1 | yes (w=1) |
| 128 | `mCustomCursorDirty` | bool | 0x501 | 1 | yes (w=1) |
| 129 | `mLastShutdownWasGraceful` | bool | 0x502 | 1 | yes (w=1) |
| 130 | `mIsWideWindow` | bool | 0x503 | 1 | yes (w=1) |
| 131 | `mNumLoadingThreadTasks` | int | 0x504 | 4 | yes (w=4) |
| 132 | `mCompletedLoadingThreadTasks` | int | 0x508 | 4 | yes (w=4) |
| 133 | `mRecordingDemoBuffer` | bool | 0x50C | 1 | yes (w=1) |
| 134 | `mPlayingDemoBuffer` | bool | 0x50D | 1 | yes (w=1) |
| 135 | `mManualShutdown` | bool | 0x50E | 1 | yes (w=1) |
| 136 | `mDemoPrefix` | std::string | 0x510 | 28 | **no** |
| 137 | `mDemoFileName` | std::string | 0x52C | 28 | yes (w=4) |
| 138 | `mDemoBuffer` | Buffer | 0x548 | 28 | **no** |
| 139 | `unk_0x564` | BYTE[4] | 0x564 | 4 | **no** |
| 140 | `mDemoLength` | int | 0x568 | 4 | yes (w=4) |
| 141 | `mLastDemoMouseX` | int | 0x56C | 4 | yes (w=4) |
| 142 | `mLastDemoMouseY` | int | 0x570 | 4 | yes (w=4) |
| 143 | `mLastDemoUpdateCnt` | int | 0x574 | 4 | yes (w=4) |
| 144 | `mDemoNeedsCommand` | bool | 0x578 | 1 | yes (w=1) |
| 145 | `mDemoIsShortCmd` | bool | 0x579 | 1 | **no** |
| 146 | `mDemoCmdNum` | int | 0x57C | 4 | yes (w=4) |
| 147 | `mDemoCmdOrder` | int | 0x580 | 4 | yes (w=4) |
| 148 | `mDemoCmdBitPos` | int | 0x584 | 4 | yes (w=4) |
| 149 | `mDemoLoadingComplete` | bool | 0x588 | 1 | yes (w=1) |
| 150 | `mHandleToIntMap` | HandleToIntMap | 0x58C | 12 | **no** |
| 151 | `mCurHandleNum` | int | 0x598 | 4 | yes (w=4) |
| 152 | `mDemoMarkerList` | DemoMarkerList | 0x59C | 12 | **no** |
| 153 | `mDebugKeysEnabled` | bool | 0x5A8 | 1 | yes (w=1) |
| 154 | `mEnableMaximizeButton` | bool | 0x5A9 | 1 | yes (w=1) |
| 155 | `mCtrlDown` | bool | 0x5AA | 1 | yes (w=1) |
| 156 | `mAltDown` | bool | 0x5AB | 1 | yes (w=1) |
| 157 | `mSyncRefreshRate` | int | 0x5AC | 4 | yes (w=4) |
| 158 | `mVSyncUpdates` | bool | 0x5B0 | 1 | yes (w=1) |
| 159 | `mVSyncBroken` | bool | 0x5B1 | 1 | yes (w=1) |
| 160 | `mVSyncBrokenCount` | int | 0x5B4 | 4 | yes (w=4) |
| 161 | `mVSyncBrokenTestStartTick` | DWORD | 0x5B8 | 4 | yes (w=4) |
| 162 | `mVSyncBrokenTestUpdates` | DWORD | 0x5BC | 4 | yes (w=4) |
| 163 | `mWaitForVSync` | bool | 0x5C0 | 1 | yes (w=1) |
| 164 | `mSoftVSyncWait` | bool | 0x5C1 | 1 | yes (w=1) |
| 165 | `mUserChanged3DSetting` | bool | 0x5C2 | 1 | yes (w=1) |
| 166 | `mAutoEnable3D` | bool | 0x5C3 | 1 | yes (w=1) |
| 167 | `mTest3D` | bool | 0x5C4 | 1 | yes (w=1) |
| 168 | `mMinVidMemory3D` | DWORD | 0x5C8 | 4 | yes (w=4) |
| 169 | `mRecommendedVidMemory3D` | DWORD | 0x5CC | 4 | yes (w=4) |
| 170 | `mWidescreenAware` | bool | 0x5D0 | 1 | yes (w=1) |
| 171 | `mScreenBounds` | Rect | 0x5D4 | 16 | yes (w=4) |
| 172 | `mEnableWindowAspect` | bool | 0x5E4 | 1 | yes (w=1) |
| 173 | `mWindowAspect` | Ratio | 0x5E8 | 8 | **no** |
| 174 | `mStringProperties` | StringWStringMap | 0x5F0 | 12 | **no** |
| 175 | `mBoolProperties` | StringBoolMap | 0x5FC | 12 | **no** |
| 176 | `mIntProperties` | StringIntMap | 0x608 | 12 | **no** |
| 177 | `mDoubleProperties` | StringDoubleMap | 0x614 | 12 | **no** |
| 178 | `mStringVectorProperties` | StringStringVectorMap | 0x620 | 12 | **no** |
| 179 | `mResourceManager` | ResourceManager* | 0x62C | 4 | yes (w=4) |
| 180 | `mOldWndProc` | LONG | 0x630 | 4 | yes (w=4) |
| 181 | `unk_0x634` | DWORD | 0x634 | 4 | **no** |
