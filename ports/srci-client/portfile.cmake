# The static library is always built; the feature "shared" adds the DLL / .so (srci::client_shared).
vcpkg_check_linkage(ONLY_STATIC_LIBRARY)

vcpkg_check_features(OUT_FEATURE_OPTIONS FEATURE_OPTIONS
    FEATURES
        shared SRCI_BUILD_SHARED
)
if("shared" IN_LIST FEATURES)
    set(VCPKG_POLICY_DLLS_IN_STATIC_LIBRARY enabled)
endif()

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO ThorstenBrach/SRCI_CLIENT_CPP
    REF "v${VERSION}"
    SHA512 6972976595a8201fc8ea64c30cdf867da408fd3019ae3da557dff6f273e8c98c048ca2a5b000008304ee9777b24022ad18ae70e49cd7ed8e166724e608a67f2f
    HEAD_REF main
)

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DSRCI_BUILD_EXAMPLES=OFF
        ${FEATURE_OPTIONS}
)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME srci_client CONFIG_PATH lib/cmake/srci_client)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")

file(INSTALL "${CMAKE_CURRENT_LIST_DIR}/usage" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
