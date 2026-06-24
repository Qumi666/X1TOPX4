/****************************************************************************
 *
 *   Copyright (C) 2026 X1TOPX4. All rights reserved.
 *
 ****************************************************************************/

#include <px4_platform_common/px4_manifest.h>

extern "C" int system_query_manifest(const char *sub, const char *val, void *out);

/* X1_480MHz stores parameters on microSD. Do not advertise the v6x SPI FRAM MTD layout. */
static const px4_mft_entry_s mtd_mft = {
	.type = MTD,
};

static const px4_mft_entry_s mft_mft = {
	.type = MFT,
	.pmft = (void *)system_query_manifest,
};

static const px4_mft_s mft = {
	.nmft = 2,
	.mfts = {
		&mtd_mft,
		&mft_mft,
	}
};

const px4_mft_s *board_get_manifest(void)
{
	return &mft;
}
