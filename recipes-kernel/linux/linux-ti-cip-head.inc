#
# CIP Core, generic profile
#
# Copyright (c) Siemens AG, 2022-2026
# Copyright (c) Texas Instruments Incorporated, 2026
#
# Authors:
#  Jan Kiszka <jan.kiszka@siemens.com>
#  Sai Sree Kartheek Adivi <s-adivi@ti.com>
#
# SPDX-License-Identifier: MIT
#

require linux-ti-cip-common.inc

# Looking up the latest commit needs network access. All recipes of the layer
# get parsed, so only do it when this recipe is the selected one. Otherwise,
# every build would depend on the kernel repository to be reachable.
def get_commit_suffix(d):
    if 'head' not in (d.getVar('PREFERRED_VERSION_linux-ti-cip') or ''):
        return ""
    try:
        return '-g' + bb.fetch2.get_srcrev(d).replace('AUTOINC+', '')
    except (bb.fetch2.FetchError, bb.fetch2.NetworkAccess):
        return ""

KERNEL_MAJOR_MINOR := "${@d.getVar('PV').split('-')[0]}"

# Releases are tagged on this branch. Use ti-linux-<version>.y-cip-cicd to
# build the not yet promoted state.
TI_CIP_BRANCH ?= "ti-linux-${KERNEL_MAJOR_MINOR}.y-cip"

PV .= "${@get_commit_suffix(d)}"

SRC_URI += "git://github.com/sskartheekadivi/linux.git;protocol=https;branch=${TI_CIP_BRANCH};name=ti-cip-kernel"
SRCREV_FORMAT = "ti-cip-kernel"
SRCREV_ti-cip-kernel = "${AUTOREV}"

S = "${WORKDIR}/git"
