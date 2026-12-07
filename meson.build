project('singularity-videos', ['vala', 'c'],
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-videos"', language: 'c')
subdir('po')

gnome = import('gnome')
cc    = meson.get_compiler('c')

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

subdir('ui')

resources = gnome.compile_resources(
  'singularity-videos-resources',
  'resources/dev.sinty.videos.gresource.xml',
  source_dir: [meson.current_source_dir(), meson.current_build_dir()],
  dependencies: main_ui
)

sources = files(
  'src/main.vala',
  'src/agent_intents.vala',
  'src/player_window.vala',
  'src/gst_player.vala',
  'src/history.vala',
  'src/mpris.vala',
  'src/seek_bar.vala',
  'src/collab_bus.vala',
  'src/library/local_source.vala',
  'src/library/thumbnails.vala',
  'src/library/media_bin.vala',
  'src/library/poster_frame.vala',
  'src/library/browse_page.vala',
  'src/library/embed_page.vala',
  'src/library/home_page.vala',
  'src/library/library.vala',
)

trim_core = files(
  'src/trim/edit_list.vala',
  'src/trim/export_settings.vala',
  'src/trim/media_probe.vala',
  'src/trim/export_backend.vala',
  'src/trim/pipeline_exporter.vala',
)
trim_deps = [dependency('gio-2.0'), gee_dep, gst_dep, gst_video_dep, gst_app_dep, gst_pbutils_dep, math_dep]
trim_args = []
if ges_dep.found()
  trim_core += files('src/trim/ges_exporter.vala')
  trim_deps += [ges_dep]
  trim_args += ['-D', 'HAVE_GES']
endif

trim_ui = files(
  'src/trim/media_strip.vala',
  'src/trim/trim_canvas.vala',
  'src/trim/trim_timeline.vala',
  'src/trim/trim_view.vala',
  'src/trim/export_dialog.vala',
)

executable('singularity-videos',
  sources + trim_core + trim_ui + [resources],
  dependencies: [gtk_dep, libsingularity_dep, dependency('libsoup-3.0'), dependency('json-glib-1.0'), dependency('libpeas-2')] + trim_deps,
  vala_args: trim_args,
  install: true
)

videos_export = executable('videos-export',
  trim_core + files('src/trim/export_cli.vala'),
  dependencies: trim_deps + [libsingularity_dep],
  vala_args: trim_args,
)

edit_list_test = executable('edit-list-test',
  trim_core + files('tests/edit_list_test.vala'),
  dependencies: trim_deps + [libsingularity_dep],
  vala_args: trim_args,
)
test('edit-list', edit_list_test)

export_test = executable('export-test',
  trim_core + files('tests/export_test.vala'),
  dependencies: trim_deps + [libsingularity_dep],
  vala_args: trim_args,
)
test('export', export_test, timeout: 900, is_parallel: false)

shared_module('videos-recent',
  files('plugin/videos_recent.vala', 'src/history.vala'),
  dependencies: [gtk_dep, libsingularity_dep, dependency('libpeas-2'), dependency('gio-unix-2.0')],
  install: true,
  install_dir: get_option('libdir') / 'singularity' / 'plugins' / 'videos-recent'
)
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
