#include "darch.h"

#include <ctype.h>
#include <rvl/os/osError.h>
#include <string.h>

typedef struct DARCHNode {
  struct DARCHNode* next;
  struct DARCHNode* subDir;
  struct DARCHNode* parent;
  struct DARCHNode* file;
  struct DARCHNode* fstNext;
  char* name;
  BOOL isDir;
  u32 entryNum;
  u32 numEntries;
} DARCHNode;

typedef struct DARCHHeader {
  u32 magic;
  s32 fstStart;
  s32 fstSize;
  s32 dataStart;
  u32 reserved[4];
} DARCHHeader;

static u32 s_allocOffset;

static inline void* darch_Alloc(u8* bufEnd, u32 maxSize, u32 size) {
  void* ptr;
  s_allocOffset += size;
  ptr = bufEnd - s_allocOffset;
  if (s_allocOffset >= maxSize)
    ptr = NULL;
  return ptr;
}

static inline s32 darch_GetTokenLen(const char* p) {
  const char* q;
  if (*p == '\0')
    return -1;
  for (q = p; *q != '/' && *q != '\0'; q++) {
  }
  return q - p;
}

static inline int darch_StricmpN(const char* s1, const char* s2, u32 len) {
  u32 i;
  if (len == 0)
    return 1;
  for (i = 0; i < len; i++) {
    if (tolower((int)*s1) != tolower((int)*s2))
      return 1;
    if (*s1 == '\0')
      return 0;
    s1++;
    s2++;
  }
  return 0;
}

static inline DARCHNode* darch_SearchSameName(DARCHNode* dir,
                                              DARCHNode* item) {
  u32 len = strlen(item->name);
  DARCHNode* cur;

  for (cur = dir->subDir; cur != NULL; cur = cur->next) {
    if (darch_StricmpN(cur->name, item->name, len) == 0 &&
        len == strlen(cur->name))
      return cur;
  }

  for (cur = dir->file; cur != NULL; cur = cur->next) {
    if (darch_StricmpN(cur->name, item->name, len) == 0 &&
        len == strlen(cur->name))
      return cur;
  }

  return NULL;
}

void darch_AddItem(DARCHNode* parent, DARCHNode* item) {
  DARCHNode* cur;
  DARCHNode** list;

  item->parent = parent;
  if (item->isDir)
    list = &parent->subDir;
  else
    list = &parent->file;

  cur = *list;
  if (cur == NULL) {
    *list = item;
    item->next = NULL;
    return;
  }

  while (cur->next != NULL) {
    cur = cur->next;
  }
  cur->next = item;
  item->next = NULL;
}

BOOL darch_MergeDirStructure(DARCHNode* dst, DARCHNode* src) {
  DARCHNode* cur;
  DARCHNode* next;
  DARCHNode* found;

  for (cur = src->subDir; cur != NULL; cur = cur->next) {
    found = darch_SearchSameName(dst, cur);
    if (found == NULL) {
      darch_AddItem(dst, cur);
    } else if (found->isDir) {
      if (!darch_MergeDirStructure(found, cur))
        return FALSE;
    } else {
      OSReport("DARCHCreate(): %s: file exists\n", dst->name);
      return FALSE;
    }
  }

  for (cur = src->file; cur != NULL; cur = next) {
    next = cur->next;
    found = darch_SearchSameName(dst, cur);
    if (found == NULL) {
      darch_AddItem(dst, cur);
    } else if (found->isDir) {
      OSReport("DARCHCreate(): %s: directory exists\n", dst->name);
      return FALSE;
    } else {
      OSReport("DARCHCreate(): %s: file exists\n", dst->name);
      return FALSE;
    }
  }

  return TRUE;
}

DARCHNode* darch_DecideOrderInFst(DARCHNode* node, u32* pNumEntries,
                                  u32* pStrSize) {
  u32 strSize;
  DARCHNode* cur;
  u32 numEntries = 1;
  DARCHNode* last = node;

  strSize = strlen(node->name) + 1;

  if (node->file != NULL)
    cur = node->file;
  else
    cur = node->subDir;

  while (cur != NULL) {
    last->fstNext = cur;
    if (cur->isDir) {
      u32 childEntries;
      u32 childStrSize;
      last = darch_DecideOrderInFst(cur, &childEntries, &childStrSize);
      cur->numEntries = childEntries;
      numEntries += childEntries;
      strSize += childStrSize;
      cur = cur->next;
    } else {
      last = cur;
      numEntries++;
      strSize += strlen(cur->name) + 1;
      if (cur->next != NULL)
        cur = cur->next;
      else
        cur = cur->parent->subDir;
    }
  }

  *pNumEntries = numEntries;
  *pStrSize = strSize;
  return last;
}

BOOL darch_GetFileChar(u32* pStrSize, u32* pNumEntries,
                       const DARCHFileInfo* fileInfo, u32 fileCount) {
  char buf1[260];
  char buf2[260];
  s32 tokLen;
  u32 i;
  s32 j;
  u32 strSize = 1;
  u32 numEntries = 1;
  const char* p;
  const char* path;
  BOOL isNew;

  for (i = 0; i < fileCount; i++) {
    path = fileInfo[i].path;

    if (strlen(path) >= 260) {
      OSReport(" %dth path name is too long! \n", i);
      return FALSE;
    }
    if (strlen(path) == 0) {
      OSReport(" %dth path name is wrong! \n", i);
      return FALSE;
    }

    p = path;
    while (*p != '\0' && (*p != '/' || p[1] != '\0')) {
      if (*p == '/')
        p++;
      tokLen = darch_GetTokenLen(p);

      strcpy(buf1, path);
      *(buf1 + (p - path) + tokLen) = '\0';

      isNew = TRUE;
      for (j = 0; j < (s32)i; j++) {
        strcpy(buf2, fileInfo[j].path);
        *(buf2 + (p - path) + tokLen) = '\0';
        if (strcmp(buf1, buf2) == 0) {
          isNew = FALSE;
          break;
        }
      }

      if (isNew) {
        numEntries++;
        strSize += tokLen + 1;
      }

      p += tokLen;
    }
  }

  *pStrSize = strSize;
  *pNumEntries = numEntries;
  return TRUE;
}

BOOL darch_CreateDirStructure(DARCHNode* root, const DARCHFileInfo* fileInfo,
                              u32 fileCount, void* arcBuf, u32 arcSize) {
  char empty;
  u32 i;
  u32 off;
  u32 dataSize = 0;
  const char* p;
  u8* bufEnd;
  DARCHNode* tmpRoot;
  DARCHNode* curParent;
  DARCHNode* node;
  s32 tokLen;
  int j;

  for (j = 0; j < fileCount - 1; j++) {
    dataSize += (fileInfo[j].size + 31) & ~31;
  }
  dataSize += fileInfo[fileCount - 1].size;

  bufEnd = (u8*)arcBuf + arcSize;

  for (i = 0; i < fileCount; i++) {
    tmpRoot = (DARCHNode*)darch_Alloc(bufEnd, dataSize, sizeof(DARCHNode));
    if (tmpRoot == NULL)
      return FALSE;

    empty = '\0';
    curParent = tmpRoot;
    p = fileInfo[i].path;

    tmpRoot->next = NULL;
    tmpRoot->subDir = NULL;
    tmpRoot->parent = tmpRoot;
    tmpRoot->name = &empty;
    tmpRoot->file = NULL;
    tmpRoot->isDir = TRUE;
    tmpRoot->entryNum = 0;

    while (*p != '\0' && (*p != '/' || p[1] != '\0')) {
      node = (DARCHNode*)darch_Alloc(bufEnd, dataSize, sizeof(DARCHNode));
      if (node == NULL)
        return FALSE;

      if (*p == '/')
        p++;
      tokLen = darch_GetTokenLen(p);

      node->name =
          (char*)darch_Alloc(bufEnd, dataSize, strlen(fileInfo[i].path) + 1);
      if (node->name == NULL)
        return FALSE;

      {
        const char* path;
        node->isDir = TRUE;
        path = fileInfo[i].path;
        node->next = NULL;
        off = p - path;
        node->subDir = NULL;
        node->parent = curParent;
        node->file = NULL;

        if (strcpy(node->name, path) == NULL)
          return FALSE;
      }

      node->name[off + tokLen] = '\0';
      p += tokLen;
      node->name += off;

      curParent->subDir = node;
      curParent = node;
    }

    curParent->parent->subDir = NULL;
    curParent->parent->file = curParent;
    curParent->isDir = FALSE;

    if (!darch_MergeDirStructure(root, tmpRoot))
      return FALSE;
  }

  return TRUE;
}

BOOL darch_ConstructFSTFromStructure(DARCHNode* root,
                                     const DARCHFileInfo* fileInfo,
                                     void* arcBuf, u32 arcSize) {
  char empty;
  u32 strSize;
  s32 numEntries;
  DARCHHeader header;
  s32 i;
  s32 fileIdx;
  u32 dataStart;
  u32 fstSize;
  u32 dataOff;
  char* strBase;
  char* strPtr;
  u8* fstPtr;
  DARCHNode* cur;
  u32 rem;
  u8* bufEnd;
  u32 off;
  s32 j;

  empty = '\0';
  root->name = &empty;
  darch_DecideOrderInFst(root, (u32*)&numEntries, &strSize);
  root->numEntries = numEntries;

  fstPtr = (u8*)arcBuf + 0x20;
  fstSize = numEntries * 12 + strSize;
  strBase = (char*)(fstPtr + numEntries * 12);
  dataStart = (fstSize + 0x3f) & ~0x1f;
  strPtr = strBase;
  dataOff = dataStart;
  fileIdx = 0;
  cur = root;

  for (i = 0; i < numEntries; i++, fstPtr += 12) {
    u32 nameOff;

    cur->entryNum = i;
    nameOff = strPtr - strBase;
    fstPtr[0] = (u8)cur->isDir;
    fstPtr[1] = (u8)(nameOff >> 16);
    fstPtr[2] = (u8)(nameOff >> 8);
    fstPtr[3] = (u8)nameOff;

    strcpy(strPtr, cur->name);
    strPtr += strlen(cur->name) + 1;

    if (cur->isDir) {
      fstPtr[4] = (u8)(cur->parent->entryNum >> 24);
      fstPtr[5] = (u8)(cur->parent->entryNum >> 16);
      fstPtr[6] = (u8)(cur->parent->entryNum >> 8);
      fstPtr[7] = (u8)cur->parent->entryNum;
      fstPtr[8] = (u8)((i + cur->numEntries) >> 24);
      fstPtr[9] = (u8)((i + cur->numEntries) >> 16);
      fstPtr[10] = (u8)((i + cur->numEntries) >> 8);
      fstPtr[11] = (u8)(i + cur->numEntries);
    } else {
      const DARCHFileInfo* info = &fileInfo[fileIdx];
      fstPtr[4] = (u8)(dataOff >> 24);
      fstPtr[5] = (u8)(dataOff >> 16);
      fstPtr[6] = (u8)(dataOff >> 8);
      fstPtr[7] = (u8)dataOff;
      fstPtr[8] = (u8)(info->size >> 24);
      fstPtr[9] = (u8)(info->size >> 16);
      fstPtr[10] = (u8)(info->size >> 8);
      // The original loads the size again here. The non-const read keeps the two loads apart.
      fstPtr[11] = (u8)((DARCHFileInfo*)info)->size;
      dataOff += (info->size + 31) & ~31;
      fileIdx++;
    }

    cur = cur->fstNext;
  }

  bufEnd = (u8*)arcBuf + arcSize;
  for (rem = arcSize - dataStart; rem != 0; rem--) {
    *(bufEnd - rem) = 0;
  }

  off = dataStart;
  for (j = 0; j < fileIdx; j++) {
    memcpy((u8*)arcBuf + off, fileInfo[j].data, fileInfo[j].size);
    off += (fileInfo[j].size + 31) & ~31;
  }

  header.magic = 0x55AA382D;
  header.fstStart = 0x20;
  header.fstSize = fstSize;
  header.dataStart = dataStart;
  header.reserved[0] = 0;
  header.reserved[1] = 0;
  header.reserved[2] = 0;
  header.reserved[3] = 0;
  memcpy(arcBuf, &header, sizeof(DARCHHeader));

  s_allocOffset = 0;
  return TRUE;
}

u32 DARCHGetArcSize(const DARCHFileInfo* fileInfo, u32 fileCount) {
  u32 strSize;
  u32 numEntries;
  u32 size;
  int i;

  if (!darch_GetFileChar(&strSize, &numEntries, fileInfo, fileCount)) {
    OSReport(" DARCHGetArcSize() : Error! \n");
    return 0;
  }

  size = (strSize + 0x20 + numEntries * 12 + 0x1f) & ~0x1f;
  for (i = 0; i < fileCount - 1; i++) {
    size += (fileInfo[i].size + 31) & ~31;
  }
  size += fileInfo[fileCount - 1].size;
  return size;
}

BOOL DARCHCreate(void* arcBuf, u32 arcSize, const DARCHFileInfo* fileInfo,
                 u32 fileCount) {
  char empty;
  DARCHNode root;

  empty = '\0';
  root.next = NULL;
  root.subDir = NULL;
  root.parent = &root;
  root.name = &empty;
  root.file = NULL;
  root.isDir = TRUE;
  root.entryNum = 0;

  if (!darch_CreateDirStructure(&root, fileInfo, fileCount, arcBuf, arcSize))
    return FALSE;

  return darch_ConstructFSTFromStructure(&root, fileInfo, arcBuf, arcSize)
             ? TRUE
             : FALSE;
}
