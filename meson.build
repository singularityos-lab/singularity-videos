project('singularity-videos', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-videos"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gnome = import('gnome')
  cc = meson.get_compiler('c')

  gtk_dep       = dependency('sit-1')
  gee_dep       = dependency('gee-0.8')
  gst_dep       = dependency('gstreamer-1.0')
  gst_video_dep = dependency('gstreamer-video-1.0')
  gst_app_dep   = dependency('gstreamer-app-1.0')
  gst_pbutils_dep = dependency('gstreamer-pbutils-1.0')
  ges_dep       = dependency('gst-editing-services-1.0', required: get_option('ges'))
  math_dep      = cc.find_library('m')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  subdir('legacy/ui')

  resources = gnome.compile_resources(
    'singularity-videos-resources',
    'resources/dev.sinty.videos.gresource.xml',
    source_dir: [meson.current_source_dir(), meson.current_build_dir()],
    dependencies: main_ui
  )

  sources = files(
    'legacy/src/main.vala',
    'legacy/src/agent_intents.vala',
    'legacy/src/player_window.vala',
    'legacy/src/gst_player.vala',
    'legacy/src/history.vala',
    'legacy/src/mpris.vala',
    'legacy/src/seek_bar.vala',
    'legacy/src/collab_bus.vala',
    'legacy/src/library/local_source.vala',
    'legacy/src/library/thumbnails.vala',
    'legacy/src/library/media_bin.vala',
    'legacy/src/library/poster_frame.vala',
    'legacy/src/library/browse_page.vala',
    'legacy/src/library/embed_page.vala',
    'legacy/src/library/home_page.vala',
    'legacy/src/library/library.vala',
  )

  trim_core = files(
    'legacy/src/trim/edit_list.vala',
    'legacy/src/trim/export_settings.vala',
    'legacy/src/trim/media_probe.vala',
    'legacy/src/trim/export_backend.vala',
    'legacy/src/trim/pipeline_exporter.vala',
  )
  trim_deps = [dependency('gio-2.0'), gee_dep, gst_dep, gst_video_dep, gst_app_dep, gst_pbutils_dep, math_dep]
  trim_args = []
  if ges_dep.found()
    trim_core += files('legacy/src/trim/ges_exporter.vala')
    trim_deps += [ges_dep]
    trim_args += ['-D', 'HAVE_GES']
  endif

  trim_ui = files(
    'legacy/src/trim/media_strip.vala',
    'legacy/src/trim/trim_canvas.vala',
    'legacy/src/trim/trim_timeline.vala',
    'legacy/src/trim/trim_view.vala',
    'legacy/src/trim/export_dialog.vala',
  )

  executable('singularity-videos',
    sources + trim_core + trim_ui + [resources],
    dependencies: [gtk_dep, libsingularity_dep, dependency('libsoup-3.0'), dependency('json-glib-1.0'), dependency('libpeas-2')] + trim_deps,
    vala_args: trim_args,
    install: true
  )

  videos_export = executable('videos-export',
    trim_core + files('legacy/src/trim/export_cli.vala'),
    dependencies: trim_deps + [libsingularity_dep],
    vala_args: trim_args,
  )

  edit_list_test = executable('edit-list-test',
    trim_core + files('legacy/tests/edit_list_test.vala'),
    dependencies: trim_deps + [libsingularity_dep],
    vala_args: trim_args,
  )
  test('edit-list', edit_list_test)

  export_test = executable('export-test',
    trim_core + files('legacy/tests/export_test.vala'),
    dependencies: trim_deps + [libsingularity_dep],
    vala_args: trim_args,
  )
  test('export', export_test, timeout: 900, is_parallel: false)

  shared_module('videos-recent',
    files('legacy/plugin/videos_recent.vala', 'legacy/src/history.vala'),
    dependencies: [gtk_dep, libsingularity_dep, dependency('libpeas-2'), dependency('gio-unix-2.0')],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'plugins' / 'videos-recent'
  )
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-videos', check: true)
  custom_target('singularity-videos',
    output: 'singularity-videos',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-videos',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-videos',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

if not get_option('legacy_vala')
  install_data(
    'data/icons/symbolic/videos-aspect-ratio-symbolic.svg',
    'data/icons/symbolic/videos-mark-in-symbolic.svg',
    'data/icons/symbolic/videos-mark-out-symbolic.svg',
    'data/icons/symbolic/videos-restore-cut-symbolic.svg',
    'data/icons/symbolic/videos-trim-end-symbolic.svg',
    'data/icons/symbolic/videos-trim-start-symbolic.svg',
    install_dir: get_option('datadir') / 'singularity-videos' / 'icons' / 'hicolor' / 'scalable' / 'actions'
  )
endif

foundation_videos_recent = get_option('foundation_videos_recent')

if not get_option('legacy_vala') and foundation_videos_recent == ''
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'videos-recent', check: true)
  videos_recent_bundle = custom_target('videos_recent-bundle',
    output: 'videos_recent-bundle',
    command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'videos-recent',
              '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
    build_always_stale: true
  )
  custom_target('videos_recent-module',
    input: videos_recent_bundle,
    output: 'libvideos-recent.so',
    command: ['cp', '@INPUT@' / 'lib' / 'libvideos-recent.so', '@OUTPUT@'],
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'plugins' / 'videos-recent'
  )
elif not get_option('legacy_vala')
  install_data(foundation_videos_recent,
    rename: 'libvideos-recent.so',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('libdir') / 'singularity' / 'plugins' / 'videos-recent'
  )
endif

install_data('plugin/videos-recent.plugin',
  install_dir: get_option('libdir') / 'singularity' / 'plugins' / 'videos-recent'
)

install_data('data/dev.sinty.videos.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.videos.json',
  install_dir: get_option('datadir') / 'singularity' / 'apps'
)
install_data('data/app-settings/dev.sinty.videos.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
install_data('data/dev.sinty.videos.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/icons/dev.sinty.videos.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.videos.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
      'data/icons/iride/layers/014.svg',
      'data/icons/iride/layers/015.svg',
      'data/icons/iride/layers/016.svg',
      'data/icons/iride/layers/017.svg',
      'data/icons/iride/layers/018.svg',
      'data/icons/iride/layers/019.svg',
      'data/icons/iride/layers/020.svg',
      'data/icons/iride/layers/021.svg',
      'data/icons/iride/layers/022.svg',
      'data/icons/iride/layers/023.svg',
      'data/icons/iride/layers/024.svg',
      'data/icons/iride/layers/025.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_data('data/capabilities/dev.sinty.Collab.Video1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities'
)

videos_service_conf = configuration_data()
videos_service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.videos.service.in',
  output: 'dev.sinty.videos.service',
  configuration: videos_service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
