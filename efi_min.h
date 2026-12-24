#ifndef ZEROEFI_EFI_MIN_H
#define ZEROEFI_EFI_MIN_H

typedef unsigned char      UINT8;
typedef unsigned short     UINT16;
typedef unsigned int       UINT32;
typedef unsigned long long UINT64;
typedef signed int         INT32;
typedef signed long long   INT64;
typedef UINT8              BOOLEAN;
typedef UINT16             CHAR16;
typedef UINT64             UINTN;
typedef UINT64             EFI_STATUS;
typedef UINT64             EFI_PHYSICAL_ADDRESS;

typedef void              *EFI_HANDLE;
typedef void              *EFI_EVENT;

#define EFIAPI
#define NULL ((void *)0)
#define TRUE  1
#define FALSE 0

#define EFI_SUCCESS             0ULL
#define EFI_LOAD_ERROR          0x8000000000000001ULL
#define EFI_INVALID_PARAMETER   0x8000000000000002ULL
#define EFI_UNSUPPORTED         0x8000000000000003ULL
#define EFI_BUFFER_TOO_SMALL    0x8000000000000005ULL
#define EFI_ACCESS_DENIED       0x800000000000000fULL
#define EFI_NOT_FOUND           0x800000000000000eULL
#define EFI_ERROR(s)            (((INT64)(s)) < 0)

#define EVT_NOTIFY_SIGNAL       0x00000200u
#define TPL_NOTIFY              16
#define TPL_HIGH_LEVEL          31

#define EFI_NATIVE_INTERFACE    0

/* AllocatePool memory types (EFI_MEMORY_TYPE enum values). */
#define EfiLoaderData           2

typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8  Data4[8];
} EFI_GUID;

typedef EFI_STATUS (EFIAPI *EFI_SET_VARIABLE)(CHAR16 *VariableName, EFI_GUID *VendorGuid,
                                              UINT32 Attributes, UINTN DataSize, void *Data);
typedef EFI_STATUS (EFIAPI *EFI_GET_VARIABLE)(CHAR16 *VariableName, EFI_GUID *VendorGuid,
                                              UINT32 *Attributes, UINTN *DataSize, void *Data);

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef struct {
    UINT8  Type;
    UINT8  SubType;
    UINT16 Length;
} EFI_DEVICE_PATH_PROTOCOL;

/* EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL (only OutputString is needed). */
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void  *Reset;
    EFI_STATUS (EFIAPI *OutputString)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, CHAR16 *String);
    void  *TestString;
    void  *QueryMode;
    void  *SetMode;
    void  *SetAttribute;
    void  *ClearScreen;
    void  *SetCursorPosition;
    void  *EnableCursor;
    void  *Mode;
};

typedef struct {
    EFI_GUID VendorGuid;
    void    *VendorTable;
} EFI_CONFIGURATION_TABLE;

typedef struct {
    UINT32 Type;
    UINT32 Pad;
    UINT64 PhysicalStart;
    UINT64 VirtualStart;
    UINT64 NumberOfPages;
    UINT64 Attribute;
} EFI_MEMORY_DESCRIPTOR;

/* EFI_BOOT_SERVICES: exact slot order from UefiSpec.h. */
typedef struct {
    EFI_TABLE_HEADER Hdr;

    UINTN (EFIAPI *RaiseTPL)(UINTN NewTpl);
    void  (EFIAPI *RestoreTPL)(UINTN OldTpl);

    void  *AllocatePages;
    void  *FreePages;
    void  *GetMemoryMap;
    EFI_STATUS (EFIAPI *AllocatePool)(UINT32 PoolType, UINTN Size, void **Buffer);
    EFI_STATUS (EFIAPI *FreePool)(void *Buffer);

    void  *CreateEvent;
    void  *SetTimer;
    void  *WaitForEvent;
    void  *SignalEvent;
    EFI_STATUS (EFIAPI *CloseEvent)(EFI_EVENT Event);
    void  *CheckEvent;

    EFI_STATUS (EFIAPI *InstallProtocolInterface)(EFI_HANDLE *Handle, EFI_GUID *Protocol,
                                                  UINTN InterfaceType, void *Interface);
    void  *ReinstallProtocolInterface;
    void  *UninstallProtocolInterface;
    EFI_STATUS (EFIAPI *HandleProtocol)(EFI_HANDLE Handle, EFI_GUID *Protocol, void **Interface);
    void  *Reserved;
    void  *RegisterProtocolNotify;
    void  *LocateHandle;
    void  *LocateDevicePath;
    void  *InstallConfigurationTable;

    EFI_STATUS (EFIAPI *LoadImage)(BOOLEAN BootPolicy, EFI_HANDLE ParentImageHandle,
                                   EFI_DEVICE_PATH_PROTOCOL *DevicePath, void *SourceBuffer,
                                   UINTN SourceSize, EFI_HANDLE *ImageHandle);
    EFI_STATUS (EFIAPI *StartImage)(EFI_HANDLE ImageHandle, UINTN *ExitDataSize, CHAR16 **ExitData);
    void  *Exit;
    void  *UnloadImage;
    void  *ExitBootServices;

    void  *GetNextMonotonicCount;
    EFI_STATUS (EFIAPI *Stall)(UINTN Microseconds);
    void  *SetWatchdogTimer;

    void  *ConnectController;
    void  *DisconnectController;

    void  *OpenProtocol;
    void  *CloseProtocol;
    void  *OpenProtocolInformation;

    void  *ProtocolsPerHandle;
    void  *LocateHandleBuffer;
    void  *LocateProtocol;
    void  *InstallMultipleProtocolInterfaces;
    void  *UninstallMultipleProtocolInterfaces;

    EFI_STATUS (EFIAPI *CalculateCrc32)(void *Data, UINTN DataSize, UINT32 *Crc32);

    void  *CopyMem;
    void  *SetMem;
    EFI_STATUS (EFIAPI *CreateEventEx)(UINT32 Type, UINTN NotifyTpl,
                                       void (EFIAPI *NotifyFunction)(EFI_EVENT, void *),
                                       void *NotifyContext, const EFI_GUID *EventGroup,
                                       EFI_EVENT *Event);
} EFI_BOOT_SERVICES;

/* EFI_RUNTIME_SERVICES: exact slot order from UefiSpec.h. */
typedef struct {
    EFI_TABLE_HEADER Hdr;

    void  *GetTime;
    void  *SetTime;
    void  *GetWakeupTime;
    void  *SetWakeupTime;

    void  *SetVirtualAddressMap;
    EFI_STATUS (EFIAPI *ConvertPointer)(UINTN DebugDisposition, void **Address);

    EFI_GET_VARIABLE GetVariable;
    void  *GetNextVariableName;
    EFI_STATUS (EFIAPI *SetVariable)(CHAR16 *VariableName, EFI_GUID *VendorGuid,
                                     UINT32 Attributes, UINTN DataSize, void *Data);

    void  *GetNextHighMonotonicCount;
    void  *ResetSystem;
    void  *UpdateCapsule;
    void  *QueryCapsuleCapabilities;
    void  *QueryVariableInfo;
} EFI_RUNTIME_SERVICES;

typedef struct {
    EFI_TABLE_HEADER                 Hdr;
    CHAR16                          *FirmwareVendor;
    UINT32                           FirmwareRevision;
    UINT32                           _Pad;
    EFI_HANDLE                       ConsoleInHandle;
    void                            *ConIn;
    EFI_HANDLE                       ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE                       StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    EFI_RUNTIME_SERVICES            *RuntimeServices;
    EFI_BOOT_SERVICES               *BootServices;
    UINTN                            NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE         *ConfigurationTable;
} EFI_SYSTEM_TABLE;

/* EFI_LOADED_IMAGE_PROTOCOL */
typedef struct {
    UINT32                       Revision;
    EFI_HANDLE                   ParentHandle;
    EFI_SYSTEM_TABLE            *SystemTable;
    EFI_HANDLE                   DeviceHandle;
    EFI_DEVICE_PATH_PROTOCOL    *FilePath;
    void                        *Reserved;
    UINT32                       LoadOptionsSize;
    void                        *LoadOptions;
    void                        *ImageBase;
    UINT64                       ImageSize;
    UINT32                       ImageCodeType;
    UINT32                       ImageDataType;
    void                        *Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

#define EFI_LOADED_IMAGE_PROTOCOL_GUID_INIT \
    { 0x5B1B31A1, 0x9562, 0x11d2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

#define EFI_DEVICE_PATH_PROTOCOL_GUID_INIT \
    { 0x09576e91, 0x6d3f, 0x11d2, { 0x8e, 0x39, 0x00, 0xa0, 0xc9, 0x69, 0x72, 0x3b } }

/* Event group GUIDs (MdePkg). */
#define EFI_EVENT_EXIT_BOOT_SERVICES_GUID_INIT \
    { 0x27ABF055, 0xB1B8, 0x4C26, { 0x80, 0x48, 0x74, 0x8F, 0x37, 0xBA, 0xA2, 0xDF } }

#define EFI_EVENT_VIRTUAL_ADDRESS_CHANGE_GUID_INIT \
    { 0x13FA7698, 0xC831, 0x49C7, { 0x87, 0xEA, 0x8F, 0x43, 0xFC, 0xC2, 0x51, 0x96 } }

#endif /* ZEROEFI_EFI_MIN_H */
