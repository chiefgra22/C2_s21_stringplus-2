#include "s21_string.h"

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef __APPLE__
#define OS_MACOS
#elif defined(__linux__)
#define OS_LINUX
#endif

#if defined(OS_MACOS)
static char *macos_error_messages[] = {
    "Success",

    "Operation not permitted",

    "No such file or directory",

    "No such process",

    "Interrupted system call",

    "Input/output error",

    "No such device or address",

    "Argument list too long",

    "Exec format error",

    "Bad file descriptor",

    "No child processes",

    "Try again",

    "Not enough memory",

    "Permission denied",

    "Bad address",

    "Block device required",

    "Device or resource busy",

    "File exists",

    "Cross-device link",

    "Not a directory",

    "Is a directory",

    "Invalid argument",

    "Too many open files in system",

    "Too many open files",

    "Inappropriate ioctl for device",

    "Text file busy",

    "File too large",

    "No space left on device",

    "Illegal seek",

    "Read-only filesystem",

    "Too many links",

    "Broken pipe",

    "Math argument out of domain of function",

    "Math result not representable",

    "Resource deadlock avoided",

    "File name too long",

    "No locks available",

    "Function not implemented",

    "Directory not empty",

    "Too many levels of symbolic links",

    "Resource temporarily unavailable",

    "No message of desired type",

    "Identifier removed",

    "Channel number out of range",

    "Level 2 not synchronized",

    "Level 3 halted",

    "Level 3 reset",

    "Link number out of range",

    "Protocol driver not attached",

    "No CSI structure available",

    "Level 2 halted",

    "Invalid request descriptor",

    "Exchange full",

    "No anouna available",

    "Invalid request code",

    "Invalid slot",

    "Deadlock condition",

    "Bad font file format",

    "No data available",

    "Timer expired",

    "Out of streams resources",

    "Machine is not on the network",

    "Package not installed",

    "Object is remote",

    "Link has been severed",

    "Advertise error",

    "Srmount error",

    "Communication error on send",

    "Protocol error",

    "Multihop attempted",

    "RFS specific error",

    "Bad message",

    "Value too large for defined data type",

    "Name not unique on network",

    "File descriptor in bad state",

    "Remote address changed",

    "Can not access a needed shared library",

    "Accessing a corrupted shared library",

    ".lib section in a.out corrupted",

    "Attempting to link in too many shared libraries",

    "Cannot exec a shared library directly",

    "Invalid or incomplete multibyte or wide character",

    "Interrupted system call should be restarted",

    "Streams pipe error",

    "Too many users",

    "Socket operation on non-socket",

    "Destination address required",

    "Message too long",

    "Protocol wrong type for socket",

    "Protocol not available",

    "Protocol not supported",

    "Socket type not supported",

    "Operation not supported on transport endpoint",

    "Protocol family not supported",

    "Address family not supported by protocol",

    "Address already in use",

    "Cannot assign requested address",

    "Network is down",

    "Network is unreachable",

    "Network dropped connection on reset",

    "Software caused connection abort",

    "Connection reset by peer",

    "No buffer space available",

    "Transport endpoint is already connected",

    "Transport endpoint is not connected",

    "Cannot send after transport endpoint shutdown",

    "Too many references: cannot splice",

    "Connection timed out",

    "Connection refused",

    "Host is down",

    "No route to host",

    "Operation already in progress",

    "Operation now in progress",

    "Stale NFS file handle",

    "Structure needs cleaning",

    "Not a XENIX named type file",

    "No XENIX semaphores available",

    "Is a named type file",

    "Remote I/O error",

    "Quota exceeded",

    "No medium found",

    "Wrong medium type",

    "Operation canceled",

    "Required key not available",

    "Key has expired",

    "Key has been revoked",

    "Key was rejected by service",

    "Owner died"

    "State not recoverable",

    "Operation terminated due to signal",

    "Hardware error detected",

    "Hardware failure",

    "Functionality not supported on this file system",

    "File too large",

    "Function not implemented",

    "No message of desired type",

    "Identifier removed",

    "Channel number out of range",

    "Level 2 halted",

    "Level 3 halted",

    "Level 3 reset",

    "Re-enter avoid (probably bug)",

    "Nested spin lock acquisition would cause deadlock",

    "Accessing a corrupted shared library"};
#endif

#if defined OS_LINUX
static char *linux_error_messages[] = {
    "Success",

    "Operation not permitted",

    "No such file or directory",

    "No such process",

    "Interrupted system call",

    "Input/output error",

    "No such device or address",

    "Argument list too long",

    "Exec format error",

    "Bad file descriptor",

    "No child processes",

    "Resource temporarily unavailable",

    "Not enough space",

    "Permission denied",

    "Bad address",

    "Block device required",

    "Device or resource busy",

    "File exists",

    "Cross-device link",

    "No such device",

    "Not a directory",

    "Is a directory",

    "Invalid argument",

    "Too many open files in system",

    "Too many open files",

    "Inappropriate ioctl for device",

    "Text file busy",

    "File too large",

    "No space left on device",

    "Illegal seek",

    "Read-only filesystem",

    "Too many links",

    "Broken pipe",

    "Numerical argument out of domain",

    "Result too large",

    "Resource deadlock avoided",

    "Filename too long",

    "No locks available",

    "Function not implemented",

    "Directory not empty",

    "Too many levels of symbolic links",

    "No message of desired type",

    "Identifier removed",

    "Channel number out of range",

    "Level 2 not synchronized",

    "Level 3 halted",

    "Level 3 reset",

    "Link number out of range",

    "Protocol driver not attached",

    "No CSI structure available",

    "Level 2 halted",

    "Invalid exchange",

    "Invalid request descriptor",

    "Exchange full",

    "No anode",

    "Invalid request code",

    "Invalid slot",

    "Bad font file format",

    "Device not a stream",

    "No data available",

    "Timer expired",

    "Out of streams resources",

    "Machine is not on the network",

    "Package not installed",

    "Object is remote",

    "Link has been severed",

    "Advertise error",

    "Srmount error",

    "Communication error on send",

    "Protocol error",

    "Multihop attempted",

    "RFS specific error",

    "Bad message",

    "Value too large for defined data type",

    "Name not unique on network",

    "File descriptor in bad state",

    "Remote address changed",

    "Can't access a needed shared library",

    "Accessing a corrupted shared library",

    ".lib section in a.out corrupted",

    "Attempting to link in too many shared libraries",

    "Cannot exec a shared library directly",

    "Illegal byte sequence",

    "Interrupted system call should be restarted",

    "Too many users",

    "Socket operation on non-socket",

    "Destination address required",

    "Message too long",

    "Protocol wrong type for socket",

    "Protocol not available",

    "Protocol not supported",

    "Socket type not supported",

    "Operation not supported",

    "Protocol family not supported",

    "Address family not supported by protocol",

    "Address already in use",

    "Cannot assign requested address",

    "Network is down",

    "Network is unreachable",

    "Network dropped connection because of reset",

    "Software caused connection abort",

    "Connection reset by peer",

    "No buffer space available",

    "Transport endpoint is already connected",

    "Transport endpoint is not connected",

    "Cannot send after transport endpoint shutdown",

    "Too many references: cannot splice",

    "Connection timed out",

    "Connection refused",

    "Host is down",

    "No route to host",

    "Operation already in progress",

    "Operation now in progress",

    "Stale NFS file handle",

    "Structure needs cleaning",

    "Not a XENIX named type file",

    "No XENIX semaphores available",

    "Is a named type file",

    "Remote I/O error",

    "Quota exceeded",

    "No medium found",

    "Wrong medium type",

    "Operation canceled",

    "Required key not available",

    "Key has expired",

    "Key has been revoked",

    "Key was rejected by service",

    "Owner died",

    "State not recoverable",

    "Operation not possible due to RF-kill",

    "Memory page has hardware error",

    "Latency timeout occurred",

    "Operation would block",

    "File too large",

    "No space left on device",

    "Disk quota exceeded",

    "Bad CPU type in executable",

    "Shared library version mismatch",

    "Major device number mismatch",

    "Minor device number mismatch",

    "Bad executable format"

    "Invalid request descriptor",

    "Cross-device link"};
#endif

char *s21_strerror(int errnum) {
#if defined(OS_MACOS)
  s21_size_t array_size = sizeof(macos_error_messages) / sizeof(char *);
  if (errnum >= 0 && errnum < (int)array_size) {
    return macos_error_messages[errnum];
  }
#elif defined(OS_LINUX)
  s21_size_t array_size = sizeof(linux_error_messages) / sizeof(char *);
  if (errnum >= 0 && errnum < (int)array_size) {
    return linux_error_messages[errnum];
  }
#endif
  int errnum2 = errnum;
  int k = 0;
  while (errnum2 / 10 != 0) {
    errnum2 /= 10;
    ++k;
  }
  char buffer[12];
  sprintf(buffer, "%d", errnum);
  char *str = (char *)malloc(sizeof(char) * 15 + sizeof(buffer));
  str[0] = '\0';
  const char *str2 = "Unknown error ";
  char *res = s21_strncat(str, str2, 14);
  char *result = s21_strncat(res, buffer, k + 1);
  result[15 + k] = '\0';
  return result;
}

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *p = (const unsigned char *)str;
  void *result = S21_NULL;
  while (n-- > 0 && result == S21_NULL) {
    if (*p == (unsigned char)c) {
      result = (void *)p;
    }
    p++;
  }
  if (result == S21_NULL) {
    result = S21_NULL;
  }
  return result;
}

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *s1 = (const unsigned char *)str1;
  const unsigned char *s2 = (const unsigned char *)str2;
  int result = 0;

  for (s21_size_t i = 0; i < n && result == 0; ++i) {
    if (s1[i] != s2[i]) {
      result = (int)(s1[i] - s2[i]);
    }
  }

  return result;
}

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *d = (unsigned char *)dest;
  const unsigned char *s = (const unsigned char *)src;

  for (s21_size_t i = 0; i < n; ++i) {
    d[i] = s[i];
  }

  return dest;
}

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *ptr = (unsigned char *)str;

  for (s21_size_t i = 0; i < n && ptr[i] && ptr != S21_NULL && (unsigned char)c;
       ++i) {
    ptr[i] = (unsigned char)c;
  }

  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  char *d = dest;
  while (*d) {
    d++;
  }

  s21_size_t i = 0;
  while (i < n && src[i]) {
    *d++ = src[i++];
  }

  *d = '\0';

  return dest;
}

char *s21_strchr(const char *str, int c) {
  char *result = S21_NULL;
  while (*str && result == S21_NULL) {
    if (*str == (char)c) {
      result = (char *)str;
    }
    str++;
  }

  if (*str == (char)c) {
    result = (char *)str;
  }
  if (result == S21_NULL) {
    result = S21_NULL;
  }
  return result;
}

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  int result = 0;

  for (s21_size_t i = 0; i < n && result == 0; ++i) {
    if (str1[i] != str2[i]) {
      result = str1[i] - str2[i];
    }
    if (str1[i] == '\0' || str2[i] == '\0') {
      result = str1[i] - str2[i];
    }
  }

  return result;
}

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  s21_size_t i;

  for (i = 0; i < n && src[i] != '\0'; ++i) {
    dest[i] = src[i];
  }

  for (; i < n; ++i) {
    dest[i] = '\0';
  }

  return dest;
}

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  const char *p1 = str1;
  s21_size_t count = 0;

  while (*p1) {
    const char *p2 = str2;

    while (*p2 && *p1 != *p2) {
      p2++;
    }

    if (!*p2) {
      count++;
      p1++;
    } else {
      break;
    }
  }

  return count;
}

s21_size_t s21_strlen(const char *str) {
  const char *s = str;
  s21_size_t length = 0;

  while (*s++) {
    length++;
  }

  return length;
}

char *s21_strpbrk(const char *str1, const char *str2) {
  const char *p1 = str1;
  char *result = S21_NULL;

  while (*p1 && result == S21_NULL) {
    const char *p2 = str2;

    while (*p2) {
      if (*p1 == *p2) {
        result = (char *)p1;
      }
      p2++;
    }
    p1++;
  }

  return result;
}

char *s21_strrchr(const char *str, int c) {
  const char *lastOccurrence = S21_NULL;

  do {
    if (*str == (char)c) {
      lastOccurrence = str;
    }
  } while (*str++);

  return (char *)lastOccurrence;
}

char *s21_strstr(const char *haystack, const char *needle) {
  const char *h = haystack;
  const char *n = needle;
  char *result = S21_NULL;

  while (*h && result == S21_NULL) {
    const char *tempH = h;
    const char *tempN = n;

    while (*tempH && *tempN && *tempH == *tempN) {
      tempH++;
      tempN++;
    }

    if (*tempN == '\0') {
      result = (char *)h;
    }

    h++;
  }

  return result;
}

char *s21_strtok(char *str, const char *delim) {
  static char *str_saved = S21_NULL;
  int error = 0;
  if (str == S21_NULL) {
    str = str_saved;
  } else {
    str_saved = str;
  }
  if (str == S21_NULL) {
    error++;
  }
  if (error == 0) {
    while (*str && s21_strpbrk(str, delim) == str) {
      str++;
    }
    if (*str == '\0' && error == 0) {
      error++;
    }
    if (error == 0) {
      char *token_end = s21_strpbrk(str, delim);
      if (token_end) {
        *token_end = '\0';
        str_saved = token_end + 1;
      } else {
        str_saved = S21_NULL;
      }
    } else {
      str = S21_NULL;
    }
  } else {
    str = S21_NULL;
  }
  return str;
}

void *s21_to_upper(const char *str) {
  s21_size_t len = strlen(str);
  char *upper_str = (char *)malloc(len + 1);

  for (s21_size_t i = 0; i < len; ++i) {
    upper_str[i] = toupper((unsigned char)str[i]);
  }

  upper_str[len] = '\0';

  return upper_str;
}

void *s21_to_lower(const char *str) {
  s21_size_t len = s21_strlen(str);
  char *lower_str = malloc(len + 1);

  for (s21_size_t i = 0; i < len; ++i) {
    lower_str[i] = tolower((unsigned char)str[i]);
  }

  lower_str[len] = '\0';

  return lower_str;
}

char *s21_trim(const char *src, const char *trim_chars) {
  char *trimmed_str;

  if (!src) {
    trimmed_str = S21_NULL;
  } else {
    s21_size_t src_len = s21_strlen(src);
    s21_size_t start = 0;
    while (start < src_len && s21_strchr(trim_chars, src[start]) != S21_NULL) {
      ++start;
    }

    s21_size_t end = src_len - 1;
    while (end >= start && s21_strchr(trim_chars, src[end]) != S21_NULL) {
      --end;
    }

    s21_size_t trimmed_length = end - start + 1;

    trimmed_str = malloc(trimmed_length + 1);

    s21_strncpy(trimmed_str, src + start, trimmed_length);
    trimmed_str[trimmed_length] = '\0';
  }

  return trimmed_str;
}

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  s21_size_t src_len = s21_strlen(src);
  s21_size_t str_len = s21_strlen(str);
  s21_size_t new_str_len = src_len + str_len;

  char *new_str = malloc(new_str_len + 1);

  s21_memcpy(new_str, src, start_index);

  s21_memcpy(new_str + start_index, str, str_len);

  s21_memcpy(new_str + start_index + str_len, src + start_index,
             src_len - start_index);

  new_str[new_str_len] = '\0';

  return new_str;
}

// s21_sprintf

#define INTTYPE(type)                \
  type value = va_arg(args, type);   \
  if (spec->h) value = (short)value; \
                                     \
  lenNumber = intToStr(value, &p, &negative);

#define UINTTYPE(type)                        \
  type value = va_arg(args, type);            \
  if (spec->h) value = (unsigned short)value; \
                                              \
  lenNumber = intToStrU(value, &p);

#define OCTTYPE(type)                         \
  type value = va_arg(args, type);            \
  if (spec->h) value = (unsigned short)value; \
                                              \
  if (value == 0 && spec->precision != 0) {   \
    *p++ = '0';                               \
  } else if (value != 0) {                    \
    while (value != 0) {                      \
      *p++ = value % 8 + '0';                 \
      value /= 8;                             \
    }                                         \
  }

#define HEXTYPE(type)                         \
  type value = va_arg(args, type);            \
  if (spec->h) value = (unsigned short)value; \
                                              \
  if (value == 0 && spec->precision != 0) {   \
    *p++ = '0';                               \
    printed = 1;                              \
  } else if (value != 0) {                    \
    printed = 1;                              \
    while (value != 0) {                      \
      if (specifier == 'x') {                 \
        *p++ = hexNumberLow[value % 16];      \
      } else if (specifier == 'X') {          \
        *p++ = hexNumberHigh[value % 16];     \
      }                                       \
                                              \
      value /= 16;                            \
    }                                         \
  }

#define DOUBLETYPE(type)                          \
  type value = va_arg(args, type);                \
                                                  \
  if (spec->precision == -1) spec->precision = 6; \
  p = doubleToStr(value, p, spec, tempStart, &negative);

#define DOUBLETYPEEXP(type)          \
  type value = va_arg(args, type);   \
                                     \
  if ((int)value == 0) {             \
    while ((int)value == 0) {        \
      value *= 10;                   \
      --exponenta;                   \
    }                                \
  } else {                           \
    while ((int)(value / 10) != 0) { \
      value /= 10;                   \
      ++exponenta;                   \
    }                                \
  }                                  \
                                     \
  p = doubleToStr(value, p, spec, tempStart, &negative);

#define DOUBLETYPESHORT(type)                                                 \
  va_list argsCopy;                                                           \
  va_copy(argsCopy, args);                                                    \
  type value = va_arg(argsCopy, type);                                        \
  va_end(argsCopy);                                                           \
  type valueStart = value;                                                    \
                                                                              \
  if ((int)value == 0) {                                                      \
    while ((int)value == 0) {                                                 \
      value *= 10;                                                            \
      --exp;                                                                  \
    }                                                                         \
  } else {                                                                    \
    while ((int)(value / 10) != 0) {                                          \
      value /= 10;                                                            \
      ++exp;                                                                  \
    }                                                                         \
  }                                                                           \
                                                                              \
  if (exp < -4 || exp >= spec->precision) {                                   \
    spec->precision =                                                         \
        min(spec->precision - exp - 1, cutNull(value, spec) - 1, spec, 1);    \
    if (spec->sharp_flag) spec->precision -= (exp - 1);                       \
                                                                              \
    p = s21_print_exp(args, p, spec, registergGeE(sp));                       \
  } else {                                                                    \
    if (!spec->sharp_flag) {                                                  \
      spec->precision =                                                       \
          min(spec->precision - exp - 1, cutNull(valueStart, spec), spec, 2); \
    } else {                                                                  \
      spec->precision = spec->precision - exp - 1;                            \
    }                                                                         \
                                                                              \
    p = s21_print_float(args, p, spec);                                       \
  }

int s21_sprintf(char *buffer, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *p = buffer;

  while (*format) {
    if (*format == '%') {
      format++;
      s21_process_format(&format, args, &p);
    } else {
      *p++ = *format;
    }

    format++;
  }

  *p = '\0';
  va_end(args);

  return p - buffer;
}

void s21_process_format(const char **format, va_list args, char **p) {
  format_spec spec;
  s21ParseFormatSpec(format, &spec, args);

  switch (**format) {
    case 'd':
      *p = s21_print_int(args, *p, &spec);
      break;
    case 'c':
      *p = s21_print_char(args, *p, &spec);
      break;
    case 's':
      *p = s21_print_str(args, *p, &spec);
      break;
    case 'f':
      *p = s21_print_float(args, *p, &spec);
      break;
    case 'x':
      *p = s21_print_hex(args, *p, &spec, 'x');
      break;
    case 'X':
      *p = s21_print_hex(args, *p, &spec, 'X');
      break;
    case 'u':
      *p = s21_print_ten(args, *p, &spec);
      break;
    case 'o':
      *p = s21_print_oct(args, *p, &spec);
      break;
    case 'e':
      *p = s21_print_exp(args, *p, &spec, 'e');
      break;
    case 'E':
      *p = s21_print_exp(args, *p, &spec, 'E');
      break;
    case 'g':
      *p = s21_print_shortest(args, *p, &spec, 'g');
      break;
    case 'G':
      *p = s21_print_shortest(args, *p, &spec, 'G');
      break;
    case 'p':
      *p = s21_print_pointer(args, *p, &spec);
      break;
    case '%':
      *p = s21_print_procent(*p);
      break;
    default:
      **p = **format;
      (*p)++;
      break;
  }
}

void s21ParseFormatSpec(const char **format, format_spec *spec, va_list args) {
  fillStructSpec(spec);
  while (**format == '-' || **format == '+' || **format == ' ' ||
         **format == '#' || **format == '0') {
    if (**format == '-') spec->left_align = 1;
    if (**format == '+') spec->plus_flag = 1;
    if (**format == ' ') spec->space_flag = 1;
    if (**format == '#') spec->sharp_flag = 1;
    if (**format == '0') spec->zero_flag = 1;
    (*format)++;
  }

  if (**format == '*') {
    spec->width = va_arg(args, int);
    (*format)++;
  } else {
    while (**format >= '0' && **format <= '9') {
      spec->width = spec->width * 10 + (**format - '0');
      (*format)++;
    }
  }

  if (**format == '.') {
    (*format)++;
    spec->precision = 0;

    if (**format == '*') {
      spec->precision = va_arg(args, int);
      (*format)++;
    } else {
      while (**format >= '0' && **format <= '9') {
        spec->precision = spec->precision * 10 + (**format - '0');
        (*format)++;
      }
    }
  }

  while (**format == 'h' || **format == 'l' || **format == 'L') {
    if (**format == 'h') spec->h = 1;
    if (**format == 'l') spec->l = 1;
    if (**format == 'L') spec->L = 1;
    (*format)++;
  }
}

void fillStructSpec(format_spec *spec) {
  spec->left_align = 0;
  spec->space_flag = 0;
  spec->plus_flag = 0;
  spec->sharp_flag = 0;
  spec->zero_flag = 0;
  spec->width = 0;
  spec->precision = -1;
  spec->h = 0;
  spec->l = 0;
  spec->L = 0;
}

char *s21_print_int(va_list args, char *p, const format_spec *spec) {
  char *tempStart = p;
  char negative = 0;
  s21_size_t lenNumber = 0;

  if (spec->l) {
    INTTYPE(long)
  } else {
    INTTYPE(int)
  }
  if (lenNumber == 1 && !spec->precision) p--;

  while (spec->precision > -1 && lenNumber < (s21_size_t)spec->precision) {
    *p++ = '0';
    ++lenNumber;
  }

  lenNumber += plusSpaceFlag(negative, &p, spec);
  leftAlign(&p, tempStart, lenNumber, spec);

  return p;
}

char *s21_print_char(va_list args, char *p, format_spec *spec) {
  if (spec->l) {
    p = s21_print_wchar(args, p, spec);
  } else {
    signed char value = (signed char)va_arg(args, int);

    if (spec->left_align && spec->width) {
      *p++ = value;

      while (spec->width > 1) {
        *p++ = ' ';
        --(spec->width);
      }
    } else {
      while (spec->width > 1) {
        *p++ = ' ';
        --(spec->width);
      }

      *p++ = value;
    }
  }

  return p;
}

char *s21_print_wchar(va_list args, char *p, format_spec *spec) {
  wchar_t value = (wchar_t)va_arg(args, wchar_t);

  if (spec->left_align && spec->width) {
    char wideChar[MB_CUR_MAX];
    int len = wctomb(wideChar, value);

    for (int i = 0; len != -1 && i < len; ++i) {
      *p++ = wideChar[i];
    }

    while (spec->width > 1) {
      *p++ = ' ';
      --(spec->width);
    }
  } else {
    while (spec->width > 1) {
      *p++ = ' ';
      --(spec->width);
    }

    char wideChar[MB_CUR_MAX];
    int len = wctomb(wideChar, value);

    for (int i = 0; len != -1 && i < len; ++i) {
      *p++ = wideChar[i];
    }
  }

  return p;
}

char *s21_print_str(va_list args, char *p, format_spec *spec) {
  if (spec->l) {
    p = s21_print_wstr(args, p, spec);
  } else {
    const char *str = va_arg(args, char *);
    if (!str) str = "(S21_NULL)";

    int i = 0;
    while (str[i]) {
      ++i;
    }
    int len = i;
    if (spec->precision != -1 && spec->precision < len) len = spec->precision;

    i = 0;
    if (spec->left_align && spec->width) {
      while ((str[i] && spec->precision == -1) ||
             (i < spec->precision && str[i])) {
        *p++ = str[i++];
      }

      while (spec->width > len) {
        *p++ = ' ';
        --(spec->width);
      }
    } else {
      while (spec->width > len) {
        *p++ = ' ';
        --(spec->width);
      }

      while ((str[i] && spec->precision == -1) ||
             (i < spec->precision && str[i])) {
        *p++ = str[i++];
      }
    }
  }

  return p;
}

char *s21_print_wstr(va_list args, char *p, format_spec *spec) {
  const wchar_t *wideStr = va_arg(args, wchar_t *);
  if (!wideStr) wideStr = L"(S21_NULL)";

  int i = 0;
  while (wideStr[i]) {
    ++i;
  }
  int len = i;
  if (spec->precision != -1 && spec->precision < len) len = spec->precision;

  i = 0;
  if (spec->left_align && spec->width) {
    while ((wideStr[i] && spec->precision == -1) ||
           (i < spec->precision && wideStr[i])) {
      char wideChar[MB_CUR_MAX];
      int lenght = wctomb(wideChar, *wideStr++);

      for (int j = 0; j < lenght; ++j) {
        *p++ = wideChar[j];
      }
    }

    while (spec->width > len) {
      *p++ = ' ';
      --(spec->width);
    }
  } else {
    while (spec->width > len) {
      *p++ = ' ';
      --(spec->width);
    }

    while ((wideStr[i] && spec->precision == -1) ||
           (i < spec->precision && wideStr[i])) {
      char wideChar[MB_CUR_MAX];
      int lenght = wctomb(wideChar, *wideStr++);

      for (int j = 0; j < lenght; ++j) {
        *p++ = wideChar[j];
      }
    }
  }

  return p;
}

char *s21_print_float(va_list args, char *p, format_spec *spec) {
  char *tempStart = p;
  char negative = 0;

  if (spec->L) {
    DOUBLETYPE(ldouble)
  } else {
    DOUBLETYPE(double)
  }

  swapNumber(tempStart, p - 1);
  leftAlign(&p, tempStart, p - tempStart, spec);

  return p;
}

char *doubleToStr(ldouble value, char *p, const format_spec *spec, char *start,
                  char *neg) {
  unsigned long long scale = pow(10.0L, spec->precision);
  value = roundl(value * scale) / scale;
  int intPart = (int)value;
  ldouble DoublePart = value - intPart;

  intToStr(intPart, &p, neg);
  plusSpaceFlag(*neg, &p, spec);
  swapNumber(start, p - 1);

  if (spec->sharp_flag || spec->precision != 0) *p++ = '.';
  if (*neg) {
    DoublePart = -DoublePart;
    *neg = 0;
  }

  if (spec->precision != 0) {
    DoublePart *= scale;
    long intPartL = (long)(DoublePart + 0.5);
    char *tempStartDecimal = p;

    s21_size_t k = intToStr(intPartL, &p, neg);
    for (s21_size_t i = 0; i < spec->precision - k; ++i) *p++ = '0';
    swapNumber(tempStartDecimal, p - 1);
  }

  return p;
}

char *s21_print_exp(va_list args, char *p, format_spec *spec, char specifier) {
  char *tempStart = p;
  int exponenta = 0;
  char negative = 0;
  if (spec->precision == -1) spec->precision = 6;

  if (spec->L) {
    DOUBLETYPEEXP(ldouble)
  } else {
    DOUBLETYPEEXP(double)
  }

  p = fillScientificNotation(specifier, p, exponenta);

  swapNumber(tempStart, p - 1);
  leftAlign(&p, tempStart, p - tempStart, spec);

  return p;
}

char *fillScientificNotation(char sp, char *p, int k) {
  if (sp == 'e')
    *p++ = 'e';
  else if (sp == 'E')
    *p++ = 'E';

  if (k >= 0)
    *p++ = '+';
  else
    *p++ = '-';

  if (abs(k) < 10) *p++ = '0';

  char negative = 0;
  intToStr(abs(k), &p, &negative);

  return p;
}

char *s21_print_hex(va_list args, char *p, const format_spec *spec,
                    char specifier) {
  char *tempStart = p;
  const char hexNumberLow[] = "0123456789abcdef";
  const char hexNumberHigh[] = "0123456789ABCDEF";
  char printed = 0;

  if (spec->l) {
    HEXTYPE(ulong)
  } else {
    HEXTYPE(unsigned)
  }

  if (spec->sharp_flag && printed) {
    if (specifier == 'x')
      *p++ = 'x';
    else if (specifier == 'X')
      *p++ = 'X';
    *p++ = '0';
  }

  leftAlign(&p, tempStart, p - tempStart, spec);

  return p;
}

char *s21_print_ten(va_list args, char *p, const format_spec *spec) {
  char *tempStart = p;
  s21_size_t lenNumber = 0;

  if (spec->l) {
    UINTTYPE(ulong)
  } else {
    UINTTYPE(unsigned)
  }
  if (lenNumber == 1 && !spec->precision) p--;

  while (spec->precision > -1 && lenNumber < (s21_size_t)spec->precision) {
    *p++ = '0';
    ++lenNumber;
  }

  leftAlign(&p, tempStart, lenNumber, spec);

  return p;
}

char *s21_print_oct(va_list args, char *p, const format_spec *spec) {
  char *tempStart = p;

  if (spec->l) {
    OCTTYPE(ulong)
  } else {
    OCTTYPE(unsigned)
  }

  if (spec->sharp_flag) *p++ = '0';

  leftAlign(&p, tempStart, p - tempStart, spec);

  return p;
}

char *s21_print_shortest(va_list args, char *p, format_spec *spec, char sp) {
  int exp = 0;
  if (spec->precision == -1) spec->precision = 6;

  if (spec->L) {
    DOUBLETYPESHORT(ldouble)
  } else {
    DOUBLETYPESHORT(double)
  }

  return p;
}

int min(int a, int b, const format_spec *spec, char fun) {
  if (b < 0) b = 0;
  if (a > spec->precision) a = spec->precision;
  if (a < 0 || (a > b && a != spec->precision)) {
    a = b;
  } else if (a == spec->precision) {
    if (fun == 1) {
      a = spec->precision - 1;
    } else if (fun == 2) {
      a = spec->precision;
    }
  }

  return a;
}

int cutNull(ldouble value, const format_spec *spec) {
  long double scale = pow(10, spec->precision);
  value = roundl(value * scale) / scale;
  value *= powl(10, spec->precision);

  long valueInt = (long)(value + 0.5);
  s21_size_t countNumber = spec->precision;

  while (valueInt % 10 == 0) {
    --countNumber;
    valueInt /= 10;
  }

  return countNumber;
}

char registergGeE(char ch) {
  if (ch == 'g')
    ch = 'e';
  else if (ch == 'G')
    ch = 'E';

  return ch;
}

char *s21_print_pointer(va_list args, char *p, format_spec *spec) {
  void *ptr = va_arg(args, void *);
  unsigned long address = (unsigned long)ptr;
  char *tempStart = p;

  if (address == 0) {
    const char *nil_str = "(nil)";

    while (*nil_str) {
      *p++ = *nil_str++;
    }
  } else {
    spec->precision = sizeof(address);
    const char hexDigits[] = "0123456789abcdef";
    *p++ = '0';
    *p++ = 'x';

    int start = 0;
    for (long i = sizeof(void *) * 2 - 1; i >= 0; --i) {
      unsigned char number = address >> (i * 4) & 0xF;
      if (number != 0) start = 1;

      if (start) *p++ = hexDigits[number];
    }
  }

  swapNumber(tempStart, p - 1);
  leftAlign(&p, tempStart, p - tempStart, spec);

  return p;
}

char *s21_print_procent(char *p) {
  *p++ = '%';
  return p;
}

s21_size_t intToStr(long value, char **p, char *neg) {
  s21_size_t lenNumber = 0;

  if (value < 0) {
    value = -value;
    *neg = 1;
  }

  do {
    *(*p)++ = value % 10 + '0';
    value /= 10;
    ++lenNumber;
  } while (value > 0);

  if (*neg) {
    *(*p)++ = '-';
    lenNumber++;
  }

  return lenNumber;
}

s21_size_t intToStrU(ulong value, char **p) {
  s21_size_t lenNumber = 0;

  do {
    *(*p)++ = value % 10 + '0';
    value /= 10;
    ++lenNumber;
  } while (value > 0);

  return lenNumber;
}

int plusSpaceFlag(char negative, char **p, const format_spec *spec) {
  int len = 0;

  if (spec->plus_flag) {
    if (!negative) {
      *(*p)++ = '+';
      ++len;
    }
  } else if (spec->space_flag) {
    if (!negative) *(*p)++ = ' ';
    ++len;
  }

  return len;
}

void leftAlign(char **p, char *start, s21_size_t len, const format_spec *spec) {
  if (spec->left_align && spec->width) {
    swapNumber(start, *p - 1);

    widthFlag(p, len, spec);
  } else {
    widthFlag(p, len, spec);

    swapNumber(start, *p - 1);
  }
}

void widthFlag(char **p, s21_size_t len, const format_spec *spec) {
  char neg = 0;

  while (len < (s21_size_t)spec->width) {
    if (spec->zero_flag) {
      if (*(*p - 1) == '-') {
        neg = 1;
        (*p)--;
        *(*p)++ = '0';
      } else {
        *(*p)++ = '0';
      }
    } else {
      *(*p)++ = ' ';
    }

    ++len;
  }

  if (neg) *(*p)++ = '-';
}

void swapNumber(char *start, char *end) {
  while (start < end) {
    char chTemp = *end;
    *end-- = *start;
    *start++ = chTemp;
  }
}

// s21_sscanf.c

int s21_sscanf(const char *p, const char *format, ...) {
  va_list args;
  va_start(args, format);
  int count = 0;

  if (*p == '\0') count = EOF;

  while (*format) {
    if (*format == '%') {
      format++;
      count += s21_process_format_scanf(&p, &format, args);
    }
    while (*p && *format == *p && *p != '%') p++;

    if (*format && *format != '%') format++;
  }

  va_end(args);

  return count;
}

int s21_process_format_scanf(const char **p, const char **format,
                             va_list args) {
  int retVal = 0;
  s21_scanf_doble(format);

  switch (*(*format)++) {
    case 'd':
      retVal += s21_scanf_int(p, args);
      break;
    case 'c':
      retVal += s21_scanf_char(p, args);
      break;
    case 'e':
    case 'E':
    case 'g':
    case 'G':
    case 'f':
      retVal += s21_scanf_double(p, args);
      break;
    case 's':
      retVal += s21_scanf_str(p, args);
      break;
    case 'x':
    case 'X':
      retVal += s21_scanf_hex(p, args);
      break;
    case 'u':
      retVal += s21_scanf_ten(p, args);
      break;
    case 'o':
      retVal += s21_scanf_oct(p, args);
      break;
    case 'i':
      retVal += s21_scanf_all_int(p, args);
      break;
    case 'p':
      retVal += s21_scanf_pointer(p, args);
      break;
    case '%':
      retVal += s21_scanf_procent(p);
      break;
    default:
      retVal = -1;
      break;
  }

  return retVal;
}

void s21_scanf_doble(const char **format) {
  if (**format == 'l') (*format)++;
}

int s21_scanf_int(const char **p, va_list args) {
  int *value = va_arg(args, int *);
  int number = 0, sign = 1, retVal = 0, i = 0;

  if (**p == '-') {
    sign = -1;
    (*p)++;
  }

  while (**p >= 48 && **p <= 57) {
    number = number * 10 + *(*p)++ - '0';
    i = 1;
  }

  if (i) {
    *value = number * sign;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_char(const char **p, va_list args) {
  int retVal = 0;
  signed char *value = va_arg(args, signed char *);

  signed char ch = *(*p)++;

  if (ch != '\0') {
    *value = ch;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_double(const char **p, va_list args) {
  double *value = va_arg(args, double *);
  double number = 0.0;
  int sign = 1, retVal = 0, i = 0;

  if (**p == '-') {
    sign = -1;
    (*p)++;
  }
  while (**p >= 48 && **p <= 57) {
    number = number * 10.0 + (double)(*(*p)++ - '0');
    i = 1;
  }
  (*p)++;

  double decimal = 1;
  while (**p >= 48 && **p <= 57) {
    number = number * decimal * 10 + (double)(*(*p)++ - '0');
    decimal *= 10.0;
    number /= decimal;
    i = 2;
  }
  if (**p == 'e' || **p == 'E') {
    (*p)++;
    int signPow = 0;
    if (*(*p)++ == '+')
      signPow = 1;
    else if (*(*p)++ == '-')
      signPow = -1;

    int power = 0;
    while (**p >= 48 && **p <= 57) {
      power = power * 10 + *(*p)++ - '0';
    }
    number *= pow(10, power * signPow);
  }
  if (i == 2) {
    *value = number * (double)sign;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_ten(const char **p, va_list args) {
  unsigned *value = va_arg(args, unsigned *);
  int retVal = 0, i = 0;

  unsigned number = 0;
  while (**p >= 48 && **p <= 57) {
    number = number * 10 + *(*p)++ - '0';
    i = 1;
  }
  if (i) {
    *value = number;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_oct(const char **p, va_list args) {
  int *value = va_arg(args, int *);
  int number = 0, retVal = 0, i = 0;

  if (**p == '0') (*p)++;

  while (**p >= 48 && **p <= 55) {
    number = number * 8 + *(*p)++ - '0';
    i = 1;
  }

  if (i) {
    *value = number;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_hex(const char **p, va_list args) {
  int *value = va_arg(args, int *);
  int number = 0, retVal = 0, i = 0;

  if (**p == '0' && (*(*p + 1) == 'x' || *(*p + 1) == 'X')) {
    (*p) += 2;
  }

  while ((**p >= 48 && **p <= 57) || (**p >= 65 && **p <= 70) ||
         (**p >= 97 && **p <= 102)) {
    if (**p >= 48 && **p <= 57) {
      number = number * 16 + *(*p)++ - '0';
    } else if (**p >= 65 && **p <= 70) {
      number = number * 16 + *(*p)++ - 55;
    } else if (**p >= 97 && **p <= 102) {
      number = number * 16 + *(*p)++ - 87;
    }

    i = 1;
  }
  if (i) {
    *value = number;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_all_int(const char **p, va_list args) {
  int retVal = 0;

  if (**p == '0' && *(*p + 1) != 'x' && *(*p + 1) != 'X') {
    retVal = s21_scanf_oct(p, args);
  } else if (**p == '0' && (*(*p)++ == 'x' || *(*p)++ == 'X')) {
    retVal = s21_scanf_hex(p, args);
  } else {
    retVal = s21_scanf_int(p, args);
  }

  return retVal;
}

int s21_scanf_str(const char **p, va_list args) {
  char *str = va_arg(args, char *);
  int i = 0, retVal = 0;

  while (**p != ' ' && **p != '\t' && **p != '\n' && **p != '\0') {
    *(str + i) = *(*p)++;
    ++i;
  }
  if (i) retVal = 1;

  *(str + i) = '\0';
  (*p)++;

  return retVal;
}

int s21_scanf_pointer(const char **p, va_list args) {
  void **ptr = va_arg(args, void **);
  long number = 0;
  long unsigned i = 0;
  int retVal = 0;

  if (**p == '0' && (*(*p + 1) == 'x' || *(*p + 1) == 'X')) {
    (*p) += 2;
  }

  while ((**p >= 48 && **p <= 57) || (**p >= 65 && **p <= 70) ||
         (**p >= 97 && **p <= 102)) {
    if (**p >= 48 && **p <= 57) {
      number = number * 16 + *(*p)++ - '0';

    } else if (**p >= 65 && **p <= 70) {
      number = number * 16 + *(*p)++ - 55;

    } else if (**p >= 97 && **p <= 102) {
      number = number * 16 + *(*p)++ - 87;
    }

    ++i;
  }

  if (i > sizeof(void *) * 2) number = 0xffffffffffffffff;
  if (i) {
    *ptr = (void *)number;
    retVal = 1;
  }

  return retVal;
}

int s21_scanf_procent(const char **p) {
  if (**p == '%') (*p)++;

  return 0;
}
