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
    SHA512 343087fabe1b4aabb5779f902297747019490060a21f97e1e466b153fd6f1cea09a2362e3bcbcf3d3443540cdda2898243e30a534c54fbe9c1859456529076c4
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
