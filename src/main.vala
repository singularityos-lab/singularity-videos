using Singularity.Apps.Videos;

int main (string[] args) {
    var app = new VideosApp ();
    return app.run (args);
}

namespace Singularity.Apps.Videos {

    public class VideosApp : Singularity.Application, Singularity.Migration.Migratable, Singularity.Startup.Bootable {

        private PlayerWindow? _player_window = null;
        private bool _trim_files = false;

        public VideosApp () {
            GLib.Object (application_id: "dev.sinty.videos",
                         flags: GLib.ApplicationFlags.HANDLES_OPEN);
            force_dark = true;
            add_main_option ("resume-last", 0, GLib.OptionFlags.NONE, GLib.OptionArg.NONE, _("Resume the last video"), null);
            add_main_option ("open-video", 0, GLib.OptionFlags.NONE, GLib.OptionArg.NONE, _("Choose a video to play"), null);
            add_main_option ("trim", 0, GLib.OptionFlags.NONE, GLib.OptionArg.NONE, _("Open the files in the trim editor"), null);
        }

        protected override int handle_local_options (GLib.VariantDict options) {
            string? action = null;
            if (options.contains ("trim")) _trim_files = true;
            if (options.contains ("resume-last")) action = "resume-last";
            else if (options.contains ("open-video")) action = "open-video";
            if (action == null) return -1;
            try {
                register (null);
            } catch (GLib.Error e) {
                warning ("videos: %s", e.message);
                return 1;
            }
            activate_action (action, null);
            return get_is_remote () ? 0 : -1;
        }

        protected override void startup () {
            base.startup ();
            string[] gst_args = {};
            unowned string[] ua = gst_args;
            Gst.init (ref ua);

            var css = new Gtk.CssProvider ();
            css.load_from_resource ("/dev/sinty/videos/style.css");
            Gtk.IconTheme.get_for_display (Gdk.Display.get_default ()).add_resource_path ("/dev/sinty/videos/icons");
            Gtk.StyleContext.add_provider_for_display (Gdk.Display.get_default (), css,
                Gtk.STYLE_PROVIDER_PRIORITY_USER + 1);

            var file_menu = new GLib.Menu ();
            var file_open = new GLib.Menu ();
            file_open.append (_("Open Video…"), "app.open");
            file_open.append (_("Open Address…"), "win.open-address");
            file_menu.append_section (null, file_open);
            var file_share = new GLib.Menu ();
            file_share.append (_("Share…"), "win.share");
            if (Singularity.Notes.NotePicker.available ()) file_share.append (_("Add Moment to a Note…"), "win.add-moment");
            file_menu.append_section (null, file_share);
            var file_close = new GLib.Menu ();
            file_close.append (_("Close Window"), "win.close");
            file_close.append (_("Quit"), "app.quit");
            file_menu.append_section (null, file_close);
            var menu = new GLib.Menu ();
            menu.append_submenu (_("File"), file_menu);
            var edit_menu = new GLib.Menu ();
            var edit_trim = new GLib.Menu ();
            edit_trim.append (_("Trim Video…"), "win.trim");
            edit_menu.append_section (null, edit_trim);
            var edit_settings = new GLib.Menu ();
            edit_settings.append (_("Settings"), "app.settings");
            edit_menu.append_section (null, edit_settings);
            menu.append_submenu (_("Edit"), edit_menu);
            var view_menu = new GLib.Menu ();
            view_menu.append (_("Fullscreen"), "win.fullscreen");
            menu.append_submenu (_("View"), view_menu);
            var playback_menu = new GLib.Menu ();
            var play_section = new GLib.Menu ();
            play_section.append (_("Play or Pause"), "win.play-pause");
            play_section.append (_("Stop"), "win.stop");
            playback_menu.append_section (null, play_section);
            var seek_section = new GLib.Menu ();
            seek_section.append (_("Skip Back 10 Seconds"), "win.skip-back");
            seek_section.append (_("Skip Forward 10 Seconds"), "win.skip-forward");
            playback_menu.append_section (null, seek_section);
            var volume_section = new GLib.Menu ();
            volume_section.append (_("Volume Up"), "win.volume-up");
            volume_section.append (_("Volume Down"), "win.volume-down");
            volume_section.append (_("Mute"), "win.mute");
            playback_menu.append_section (null, volume_section);
            menu.append_submenu (_("Playback"), playback_menu);
            set_menubar (menu);

            var act_settings = new GLib.SimpleAction ("settings", null);
            act_settings.activate.connect (() => {
                try {
                    Singularity.Shell.ShellService shell = GLib.Bus.get_proxy_sync (GLib.BusType.SESSION, "dev.sinty.desktop", "/dev/sinty/Shell");
                    shell.open_app_settings ("dev.sinty.videos");
                } catch (GLib.Error e) {
                    warning ("Failed to open settings: %s", e.message);
                }
            });
            add_action (act_settings);
            VideosIntents.install (this);
            set_accels_for_action ("app.settings", { "<Control>comma" });
            set_accels_for_action ("app.open", { "<Control>o" });
            set_accels_for_action ("win.trim", { "<Control>t" });
            set_accels_for_action ("win.sidebar", { "F9" });
            set_accels_for_action ("win.open-address", { "<Control>l" });
            set_accels_for_action ("win.search", { "<Control>f" });
            set_accels_for_action ("win.close", { "<Control>w" });
            set_accels_for_action ("win.fullscreen", { "F11" });
            set_accels_for_action ("win.play-pause", { "<Control>space" });
            set_accels_for_action ("win.stop", { "<Control>period" });
            set_accels_for_action ("win.skip-back", { "<Control><Shift>Left" });
            set_accels_for_action ("win.skip-forward", { "<Control><Shift>Right" });
            set_accels_for_action ("win.volume-up", { "<Control>Up" });
            set_accels_for_action ("win.volume-down", { "<Control>Down" });
            set_accels_for_action ("win.mute", { "<Control>m" });

            var act_open = new GLib.SimpleAction ("open", null);
            act_open.activate.connect (() => {
                if (_player_window != null) _player_window.open_file_dialog ();
            });
            add_action (act_open);

            var act_resume = new GLib.SimpleAction ("resume-last", null);
            act_resume.activate.connect (() => {
                activate ();
                _player_window.resume_last ();
            });
            add_action (act_resume);

            var act_open_video = new GLib.SimpleAction ("open-video", null);
            act_open_video.activate.connect (() => {
                activate ();
                _player_window.open_file_dialog ();
            });
            add_action (act_open_video);

            var act_quit = new GLib.SimpleAction ("quit", null);
            act_quit.activate.connect (() => quit ());
            add_action (act_quit);
        }

        private uint _collab_bus_id = 0;

        public override bool dbus_register (GLib.DBusConnection connection, string object_path) throws GLib.Error {
            if (!base.dbus_register (connection, object_path)) return false;
            _collab_bus_id = connection.register_object ("/dev/sinty/videos/Collab", new VideoCollabBus (this));
            return true;
        }

        public override void dbus_unregister (GLib.DBusConnection connection, string object_path) {
            if (_collab_bus_id != 0) connection.unregister_object (_collab_bus_id);
            _collab_bus_id = 0;
            base.dbus_unregister (connection, object_path);
        }

        public void join_together (string session, string title, string snapshot, string role, string from) {
            var t = new Singularity.Collab.PlayTogether ("Video", title, false);
            t.join (session, snapshot, role, from);
            ensure_window ().attach_together (t);
        }

        public PlayerWindow ensure_window () {
            activate ();
            return _player_window;
        }

        public Singularity.Startup.Plan build_plan (Singularity.Startup.Request request) {
            var plan = new Singularity.Startup.Plan ();
            plan.version = "videos-1";
            if (request.kind == Singularity.Startup.RequestKind.SERVICE) {
                plan.main ("ready", Singularity.Startup.Category.PREPARE, (c) => {})
                    .reaches (Singularity.Startup.Milestone.SHELL_READY)
                    .reaches (Singularity.Startup.Milestone.CONTENT_READY)
                    .reaches (Singularity.Startup.Milestone.INTERACTIVE);
                return plan;
            }
            var window = plan.main ("window", Singularity.Startup.Category.SHELL, (c) => {
                show_window ();
                c.window = _player_window;
            }).reaches (Singularity.Startup.Milestone.SHELL_READY);
            if (request.kind == Singularity.Startup.RequestKind.OPEN) {
                var files = request.files ();
                plan.main ("open-file", Singularity.Startup.Category.CONTENT, (c) => open_files (files))
                    .depends_on ("window")
                    .reaches (Singularity.Startup.Milestone.CONTENT_READY)
                    .reaches (Singularity.Startup.Milestone.INTERACTIVE);
            } else {
                window.reaches (Singularity.Startup.Milestone.CONTENT_READY).reaches (Singularity.Startup.Milestone.INTERACTIVE);
            }
            return plan;
        }

        public void handle_request (Singularity.Startup.Request request) {
            show_window ();
            if (request.kind == Singularity.Startup.RequestKind.OPEN) open_files (request.files ());
        }

        private void show_window () {
            // Re-activation must NOT spawn a second window - GTK / the
            // portal can call `activate()` multiple times during a single
            // session (e.g. after FileChooserNative completes, or when the
            // user reactivates from the dock). Without this guard you end
            // up with the original window still on the welcome screen plus
            // a brand-new window playing the file.
            if (_player_window == null) {
                _player_window = new PlayerWindow (this);
            }
            _player_window.present ();
        }

        public GLib.Variant save_model () {
            return new GLib.VariantDict ().end ();
        }

        public async void restore_model (GLib.Variant model) throws GLib.Error {
        }

        public string window_kind (Gtk.Window window) {
            return (window is PlayerWindow) ? "player" : "";
        }

        public GLib.Variant save_window (Gtk.Window window) {
            return ((PlayerWindow) window).save_migration ();
        }

        public string[] files () {
            return _player_window != null ? _player_window.migration_files () : new string[0];
        }

        public async Gtk.Window? rebuild_window (string kind, GLib.Variant data) throws GLib.Error {
            if (kind != "player") return null;
            if (_player_window != null) {
                _player_window.shutdown ();
                _player_window.destroy ();
            }
            _player_window = new PlayerWindow (this);
            yield _player_window.restore_migration (data);
            return _player_window;
        }

        private void open_files (GLib.File[] files) {
            if (files.length == 0 || _player_window == null) return;
            if (_trim_files) {
                _trim_files = false;
                _player_window.open_trim_files (files);
                return;
            }
            _player_window.open_file (files[0]);
        }
    }
}
