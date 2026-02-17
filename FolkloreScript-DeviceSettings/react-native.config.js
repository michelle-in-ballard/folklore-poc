module.exports = {
    dependency: {
      platforms: {
        folklore: {
          autolink: {
            FolkloreDeviceSettingsManager: {
              libraryName: 'libfolklorescript-folklore-device-settings-manager-lib-1.so',
              linkDynamic: true,
              components: [],
              turbomodules: ['FolkloreDeviceSettingsManager'],
            },
          },
        },
      },
    },
  };
