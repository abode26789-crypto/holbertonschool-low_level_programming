#include <elf.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * number - Decode an unsigned integer in either byte order.
 * @p: First byte.
 * @size: Field width.
 * @big: Nonzero for big endian.
 *
 * Return: Decoded value.
 */
unsigned long number(unsigned char *p, int size, int big)
{
	unsigned long value = 0;
	int i;

	for (i = 0; i < size; i++)
		value = (value << 8) | p[big ? i : size - 1 - i];
	return (value);
}

/**
 * show_abi - Print the operating system ABI.
 * @id: ELF OS identifier.
 */
void show_abi(unsigned int id)
{
	const char *names[] = {
		"UNIX - System V", "UNIX - HP-UX", "UNIX - NetBSD",
		"UNIX - GNU", NULL, NULL, "UNIX - Solaris", "UNIX - AIX",
		"UNIX - IRIX", "UNIX - FreeBSD", "UNIX - TRU64",
		"Novell - Modesto", "UNIX - OpenBSD", "VMS - OpenVMS",
		"HP - Non-Stop Kernel", "AROS", "FenixOS", "Nuxi CloudABI"
	};

	if (id < sizeof(names) / sizeof(names[0]) && names[id])
		printf("%s\n", names[id]);
	else if (id == 97)
		printf("ARM\n");
	else if (id == 255)
		printf("Standalone App\n");
	else
		printf("<unknown: %x>\n", id);
}

/**
 * show_header - Display the ELF identification and entry address.
 * @h: Header bytes.
 */
void show_header(unsigned char *h)
{
	int i, big = h[EI_DATA] == ELFDATA2MSB;
	int wide = h[EI_CLASS] == ELFCLASS64;
	unsigned long type = number(h + 16, 2, big);
	const char *types[] = {
		"NONE (None)", "REL (Relocatable file)", "EXEC (Executable file)",
		"DYN (Shared object file)", "CORE (Core file)"
	};

	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
		printf("%s%02x", i ? " " : "", h[i]);
	printf("\n  Class:                             ELF%d\n", wide ? 64 : 32);
	printf("  Data:                              2's complement, %s endian\n",
	       big ? "big" : "little");
	printf("  Version:                           %u%s\n", h[EI_VERSION],
	       h[EI_VERSION] == EV_CURRENT ? " (current)" : "");
	printf("  OS/ABI:                            ");
	show_abi(h[EI_OSABI]);
	printf("  ABI Version:                       %u\n", h[EI_ABIVERSION]);
	printf("  Type:                              ");
	if (type <= ET_CORE)
		printf("%s\n", types[type]);
	else
		printf("<unknown>: %lx\n", type);
	printf("  Entry point address:               0x%lx\n",
	       number(h + 24, wide ? 8 : 4, big));
}

/**
 * main - Inspect a 32-bit or 64-bit ELF file.
 * @argc: Argument count.
 * @argv: Program name and input file.
 *
 * Return: Zero on success or 98 on error.
 */
int main(int argc, char **argv)
{
	unsigned char h[64];
	ssize_t n;
	int fd;

	fd = argc == 2 ? open(argv[1], O_RDONLY) : -1;
	if (fd < 0)
	{
		dprintf(STDERR_FILENO, "Error: expected one readable file\n");
		return (98);
	}
	n = read(fd, h, sizeof(h));
	if (close(fd) < 0 || n < 52 || h[0] != ELFMAG0 ||
	    h[1] != ELFMAG1 || h[2] != ELFMAG2 || h[3] != ELFMAG3 ||
	    (h[EI_CLASS] != ELFCLASS32 && h[EI_CLASS] != ELFCLASS64) ||
	    (h[EI_CLASS] == ELFCLASS64 && n < 64))
	{
		dprintf(STDERR_FILENO, "Error: invalid ELF header\n");
		return (98);
	}
	show_header(h);
	return (0);
}
