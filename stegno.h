#ifndef STEGNO_H
#define STEGNO_H

#include "declaration.h"

/*
 * ═══════════════════════════════════════════════════════════════
 *  LSB STEGANOGRAPHY  —  24-bit uncompressed BMP images only
 * ═══════════════════════════════════════════════════════════════
 *
 * Each bit of the secret payload is stored in the Least Significant
 * Bit of one pixel-data byte.  Hiding N bytes of data consumes 8*N
 * bytes from the pixel area — completely invisible to the human eye.
 *
 * Layout inside the pixel data (starting at the BMP pixel offset):
 *
 *   [ 0  ..  31 ]   4-byte ASCII magic "BANK"  (32 pixel bytes)
 *   [ 32 ..  63 ]   4-byte payload length, big-endian (32 pixel bytes)
 *   [ 64 .. end ]   actual payload  (8 * data_len pixel bytes)
 *
 * Minimum image size needed for a full Account struct (~560 bytes):
 *   (4 + 4 + 560) * 8 = 4 544 pixel bytes  ≈  a 39 × 39 BMP.
 * Any normal photo is more than large enough.
 * ═══════════════════════════════════════════════════════════════
 */

#define LSB_MAGIC      "BANK"
#define LSB_MAGIC_LEN   4

/* ── Helper: read pixel-data offset from a 54-byte BMP header ── */
static unsigned int bmp_pixel_offset(const unsigned char hdr[54])
{
    return (unsigned int) hdr[10]
         | ((unsigned int)hdr[11] <<  8)
         | ((unsigned int)hdr[12] << 16)
         | ((unsigned int)hdr[13] << 24);
}

/* ── Helper: embed one byte into 8 consecutive pixel bytes ───── */
static void embed_byte_lsb(FILE *fp, unsigned char b, int *err)
{
    unsigned char pix;
    long pos;
    int bit;
    if (*err) return;
    for (bit = 7; bit >= 0; bit--)
    {
        pos = ftell(fp);
        if (fread(&pix, 1, 1, fp) != 1) { *err = 1; return; }
        pix = (pix & 0xFE) | ((b >> bit) & 1);
        fseek(fp, pos, SEEK_SET);
        fwrite(&pix, 1, 1, fp);
    }
}

/* ── Helper: extract one byte from 8 consecutive pixel bytes ─── */
static unsigned char extract_byte_lsb(FILE *fp, int *err)
{
    unsigned char pix = 0, val = 0;
    int bit;
    if (*err) return 0;
    for (bit = 7; bit >= 0; bit--)
    {
        if (fread(&pix, 1, 1, fp) != 1) { *err = 1; return 0; }
        val |= (unsigned char)((pix & 1) << bit);
    }
    return val;
}


/* ═══════════════════════════════════════════════════════════════
   lsb_embed
   Hide 'data_len' bytes from 'data' inside the BMP at 'img_path'.
   Returns 1 on success, 0 on failure.
   ═══════════════════════════════════════════════════════════════ */
int lsb_embed(const char *img_path, const unsigned char *data, int data_len)
{
    FILE          *fp;
    unsigned char  hdr[54];
    unsigned char  len_bytes[4];
    long           pix_off, sz, needed;
    int            i, err = 0;

    if (!img_path || img_path[0] == '\0') return 0;

    fp = fopen(img_path, "rb+");
    if (!fp) {
        printf("[Stegno] Cannot open image: %s\n", img_path);
        return 0;
    }

    /* Validate BMP signature */
    if (fread(hdr, 1, 54, fp) != 54 || hdr[0] != 'B' || hdr[1] != 'M') {
        printf("[Stegno] Not a valid 24-bit BMP file.\n");
        fclose(fp); return 0;
    }

    /* Check the image has enough pixel bytes */
    pix_off = (long)bmp_pixel_offset(hdr);
    fseek(fp, 0, SEEK_END);
    sz      = ftell(fp);
    needed  = (long)(LSB_MAGIC_LEN + 4 + data_len) * 8;

    if ((sz - pix_off) < needed) {
        printf("[Stegno] Image too small: need %ld pixel bytes, only %ld available.\n",
               needed, sz - pix_off);
        fclose(fp); return 0;
    }

    fseek(fp, pix_off, SEEK_SET);

    /* 1. Embed 4-byte magic "BANK" */
    for (i = 0; i < LSB_MAGIC_LEN; i++)
        embed_byte_lsb(fp, (unsigned char)LSB_MAGIC[i], &err);

    /* 2. Embed payload length as 4 bytes, big-endian */
    len_bytes[0] = (unsigned char)((data_len >> 24) & 0xFF);
    len_bytes[1] = (unsigned char)((data_len >> 16) & 0xFF);
    len_bytes[2] = (unsigned char)((data_len >>  8) & 0xFF);
    len_bytes[3] = (unsigned char)( data_len        & 0xFF);
    for (i = 0; i < 4; i++)
        embed_byte_lsb(fp, len_bytes[i], &err);

    /* 3. Embed actual payload */
    for (i = 0; i < data_len; i++)
        embed_byte_lsb(fp, data[i], &err);

    fflush(fp);
    fclose(fp);

    if (err) {
        printf("[Stegno] Error occurred while embedding.\n");
        return 0;
    }

    printf("[Stegno] %d bytes embedded in '%s' via LSB.\n", data_len, img_path);
    return 1;
}


/* ═══════════════════════════════════════════════════════════════
   lsb_extract
   Recover 'data_len' bytes from the BMP at 'img_path' into 'data'.
   Returns 1 on success, 0 on failure.
   ═══════════════════════════════════════════════════════════════ */
int lsb_extract(const char *img_path, unsigned char *data, int data_len)
{
    FILE          *fp;
    unsigned char  hdr[54];
    char           magic[LSB_MAGIC_LEN + 1];
    int            embedded_len = 0, i, err = 0;
    long           pix_off;

    if (!img_path || img_path[0] == '\0') return 0;

    fp = fopen(img_path, "rb");
    if (!fp) {
        printf("[Stegno] Cannot open image: %s\n", img_path);
        return 0;
    }

    if (fread(hdr, 1, 54, fp) != 54 || hdr[0] != 'B' || hdr[1] != 'M') {
        printf("[Stegno] Not a valid BMP file.\n");
        fclose(fp); return 0;
    }

    pix_off = (long)bmp_pixel_offset(hdr);
    fseek(fp, pix_off, SEEK_SET);

    /* 1. Verify magic */
    memset(magic, 0, sizeof(magic));
    for (i = 0; i < LSB_MAGIC_LEN; i++)
        magic[i] = (char)extract_byte_lsb(fp, &err);

    if (err || memcmp(magic, LSB_MAGIC, LSB_MAGIC_LEN) != 0) {
        printf("[Stegno] Magic mismatch — no hidden data found in this image.\n");
        fclose(fp); return 0;
    }

    /* 2. Read the embedded payload length */
    for (i = 0; i < 4; i++)
        embedded_len = (embedded_len << 8) | extract_byte_lsb(fp, &err);

    if (err || embedded_len != data_len) {
        printf("[Stegno] Length mismatch (embedded %d, expected %d).\n",
               embedded_len, data_len);
        fclose(fp); return 0;
    }

    /* 3. Extract payload */
    for (i = 0; i < data_len; i++)
        data[i] = extract_byte_lsb(fp, &err);

    fclose(fp);

    if (err) {
        printf("[Stegno] Read error during extraction.\n");
        return 0;
    }

    return 1;
}

#endif /* STEGNO_H */
