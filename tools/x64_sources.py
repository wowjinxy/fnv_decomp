"""Prepare native Windows build inputs from the original matching sources."""

from x64_startup_objects import port_objects
from x64_startup_targets import port_targets
from x64_startup_textures import port_textures
from x64_radio import port_radio
from x64_startup_vertex_buffers import port_vertex_buffers
from x64_startup_shaders import port_shaders

from pathlib import Path
from collections import defaultdict
import hashlib
import re
import shutil

from x64_fixes import port_modern_dependencies
from x64_startup import port_startup
from x64_character_state import port_controller_reads
from x64_controller_id import port_controller_id
from x64_fall_state import port_fall_state
from x64_controller_position import port_controller_position
from x64_proxy_shape import port_proxy_shape
from x64_havok_object import port_havok_object
from x64_proxy_velocity import port_proxy_velocity
from x64_havok_zero import port_havok_zero
from x64_havok_identity import port_havok_identity
from x64_havok_assign import port_havok_assign
from x64_shape_info import port_shape_info
from x64_rigid_velocity import port_rigid_velocity
from x64_island import port_island
from x64_dict_arrays import port_dict_arrays
from x64_mesh_arrays import port_mesh_arrays
from x64_aabb_index import port_aabb_index
from x64_kd_query import port_kd_query
from x64_monitor_slot import port_monitor_slot
from x86_monitor_owners import monitor_owners
from x86_curve_owners import curve_owners
from x86_vehicle_owners import vehicle_owners
from x86_scene_owners import scene_owners
from x86_world_owners import world_owners
from x86_geometry_owners import geometry_owners
from x86_iterator_owners import iterator_owners
from x86_process_owners import process_owners
from x86_collision_accessors import collision_accessors
from x86_vector_owner import vector_owner
from x86_vector_mul import vector_mul
from x86_staging_owners import staging_owners
from x86_nitarray_owner import nitarray_owner
from x86_matching_drivers import separate_drivers
from x86_player_owners import player_owners
from x86_variant_helpers import variant_helpers
from x86_vertex_counts import vertex_counts
from x86_skin_bones import skin_bones
from x86_face_geometry import face_geometry
from x86_shader_loaders import shader_loaders
from x86_rtti_owners import rtti_owners
from x86_texture_sets import texture_sets
from x86_combat_targets import group_accessors
from x86_native_keys import native_keys
from x86_refcount_calls import native_refcounts
from x86_clone_map import clone_map
from x86_task_reference import task_references
from x86_thread_interface import thread_interface
from x86_task_queue import task_queue
from x86_sound_list import sound_list
from x86_obstacle_queue import obstacle_queue
from x86_reference_queue import reference_queue
from x86_task_map import task_map
from x86_task_map_insert import task_map_insert
from x86_task_map_remove import task_map_remove
from x86_task_map_iterator import task_map_iterator
from x86_precision_timer import precision_timer
from x86_media_state import media_state
from x86_media_access import media_access
from x86_collision_tables import collision_tables
from x86_collision_stream import collision_stream
from x86_collision_pairs import collision_pairs
from x86_collision_contacts import collision_contacts
from x86_collision_distances import collision_distances
from x86_collision_data import collision_data
from x86_world_callbacks import world_callbacks
from x86_world_walk import world_walk
from x86_world_filter import world_filter
from x86_loaded_bound import loaded_bound
from x86_water_root import water_root
from x86_water_settings import water_settings
from x86_water_defaults import water_defaults
from x86_water_system import water_system
from x86_water_startup import water_startup
from x86_water_display import water_display
from x86_collision_triangles import collision_triangles
from x86_system_callback import system_callback
from x86_file_cache import file_cache
from x86_warning_context import warning_context
from x86_message_owner import message_owner
from x86_loaded_references import loaded_references
from x86_tree_manager import tree_manager
from x86_terrain_roots import terrain_roots
from x86_menu_roots import menu_roots
from x86_splatter import splatter
from x86_shader_init import shader_init
from x86_radio_sync import radio_sync
from x86_frame_clock import frame_clock
from x86_display_passes import display_passes
from x86_gpu_caps import gpu_caps
from x86_lod_fade import lod_fade
from x86_dimmers import dimmers
from x86_render_targets import render_targets
from x86_output_flags import output_flags
from x86_shader_options import shader_options
from x86_viewport import viewport
from x86_shader_level import shader_level
from x86_multisample import multisample
from x86_converter import image_converter
from x86_converter_classes import converter_classes
from x86_texture_transforms import texture_transforms
from x86_look_at_loader import look_at_loader
from x86_main_readers import main_readers
from x86_save_maps import save_maps
from x86_form_changes import form_changes
from x86_unloaded_form import unloaded_form
from x86_save_initial import save_initial
from x86_reconstruct import reconstruct
from x86_damage_map import damage_map
from x86_world_models import world_models
from x86_blur_settings import blur_settings
from x86_motion_blur import motion_blur
from x86_pause_menu import pause_menu
from x86_shader_sdm import shader_sdm
from x86_frame_state import frame_state
from x86_parallel_update import parallel_update
from x86_ui_queries import ui_queries
from x86_search_path import search_path
from x86_main_sdm import main_sdm
from x86_menu_detach import menu_detach
from x86_menu_lists import menu_lists
from x86_menu_visibility import menu_visibility
from x86_menu_registry import menu_registry
from x86_book_arrays import book_arrays
from x86_book_instances import book_instances
from x86_book_cameras import book_cameras
from x86_manager_slots import manager_slots
from x86_impact_history import impact_history
from x86_nav_render import nav_render
from x86_menu_background import menu_background
from x86_canopy import canopy
from x86_accumulator import accumulator, accumulator_lifetime
from x86_instances import instance_rendering
from x86_shader_callbacks import shader_callbacks
from x86_shader_locks import shader_locks
from x86_render_merge import render_merge
from x86_pass_tree import pass_tree
from x86_pass_dispatch import pass_dispatch
from x86_particle_loaders import particle_loaders
from x86_particle_float import particle_float
from x86_particle_bool import particle_bool
from x86_particle_position import particle_position
from x86_time_slots import time_slots
from x86_startup_loaders import startup_loaders
from x86_persistent_textures import persistent_textures
from x86_startup_constructors import startup_constructors
from x86_shader_map_names import shader_map_names
from x86_keyframe_manager import keyframe_manager
from x86_shader_packing import shader_packing
from x86_shader_declaration import shader_declaration
from x86_pass_stages import pass_stages
from x86_error_shader import error_shader
from x86_presented_targets import presented_targets
from x86_vertex_upload import vertex_upload
from x86_precache import precache
from x86_recreate import recreate_device
from x86_shader_reset import shader_reset
from x86_target_binding import target_binding
from x86_additional_depth import additional_depth
from x86_texture_maps import texture_maps
from x86_world_callers import world_callers
from x86_world_transform import world_transform
from x86_scene_basis import scene_basis
from x86_camera_aim import camera_aim
from x86_camera_stream import camera_stream
from x86_camera_clone import camera_clone
from x86_screen_camera import screen_camera
from x86_screen_texture import screen_texture
from x86_dither_property import dither_property
from x86_net_copy import net_copy
from x86_alpha_property import alpha_property
from x86_fog_property import fog_property
from x86_stencil_property import stencil_property
from x86_av_palette import av_palette
from x86_shade_property import shade_property
from x86_culling_property import culling_property
from x86_sort_adjust import sort_adjust
from x86_ordered_node import ordered_node
from x86_value_node import value_node
from x86_scene_clone import scene_clone
from x86_bound_queries import bound_queries
from x86_face_node import face_node
from x86_screen_lod import screen_lod
from x86_bsp_node import bsp_node
from x86_billboard_node import billboard_node
from x86_skin_data import skin_data
from x86_skin_instance import skin_instance
from x86_skin_partition import skin_partition
from x86_dismember_skin import dismember_skin
from x86_ni_accumulator import ni_accumulator
from x86_agd_stream import agd_stream
from x86_agd_objects import agd_objects
from x86_bs_fog import bs_fog
from x86_sky_roots import sky_roots
from x86_sky_settings import sky_settings
from x86_world_sky import world_sky
from x86_sky_update import sky_update
from x86_precip_update import precip_update
from x86_atomic_counts import atomic_counts
from x86_process_phases import process_phases
from x86_actor_restore import actor_restore
from x86_magic_light import magic_light
from x86_vats_state import vats_state
from x86_actor_fields import actor_fields
from x86_script_runner import script_runner
from x86_projectile_list import projectile_list
from x86_actor_fade import actor_fade
from x86_player_reset import player_reset
from x86_audio_fade import audio_fade
from x86_audio_queue import audio_queue
from x86_audio_manager import audio_manager
from x86_audio_thread import audio_thread
from x86_audio_precache import audio_precache
from x86_audio_state import audio_state
from x86_terminal_geometry import terminal_geometry
from x86_model_release import model_release
from x86_menu_scene import menu_scene
from x86_scene_children import scene_children
from x86_shadow_queue import shadow_queue
from x86_shadow_dispatch import shadow_dispatch, shadow_object_lights
from x86_renderer_diagnostics import renderer_diagnostics
from x86_image_texture import image_texture
from x86_shader_creators import shader_creators
from x86_creator_map import creator_map
from x86_adapter_formats import adapter_formats
from x86_d3d9_loader import d3d9_loader
from x86_d3d9_interface import d3d9_interface
from x86_render_formats import render_formats
from x86_system_desc import system_desc
from x86_pool_locks import pool_locks
from x86_particle_tasks import particle_tasks
from x86_screen_pool import screen_pool
from x86_screen_geometry import screen_geometry
from x86_triangle_data import triangle_data
from x86_geometry_slots import geometry_slots
from x86_geometry_comparison import geometry_comparison
from x86_dynamic_triangles import dynamic_triangles
from x86_triangle_normals import triangle_normals
from x86_geometry_lifetime import geometry_lifetime
from x86_triangle_objects import triangle_objects
from x86_old_screen_data import old_screen_data
from x86_particle_objects import particle_objects
from x86_particle_mesh_objects import particle_mesh_objects
from x86_particle_system_objects import particle_system_objects
from x86_particle_cloning import particle_cloning
from x86_particle_emission import particle_emission
from x86_mesh_emitter import mesh_emitter
from x86_modifier_binding import modifier_binding
from x86_combat_dialogue import combat_dialogue
from x86_message_queue import message_queue
from x86_clone_process import clone_process
from x86_controller_lifetime import controller_lifetime
from x86_controller_loaders import controller_loaders
from x86_controller_containers import controller_containers
from x86_manager_binding import manager_binding
from x86_sequence_loader import sequence_loader
from x86_float_slots import float_slots
from x86_alpha_loader import alpha_loader
from x86_shader_controllers import shader_controllers
from x86_uv_controller import uv_controller
from x86_uv_data import uv_data
from x86_material_registry import material_registry
from x86_material_library import material_library
from x86_metrics import metrics
from x86_shader_factory import shader_factory
from x86_shader_constants import shader_constants
from x86_factory_maps import factory_maps
from x86_program_factory import program_factory
from x86_d3d_factory import d3d_factory
from x86_geometry_groups import geometry_groups
from x86_geometry_dispatch import geometry_dispatch
from x86_light_manager import light_manager
from x86_shader_dispatch import shader_dispatch
from x86_shader_devices import shader_devices
from x86_shadow_consumers import shadow_consumers
from x86_texture_purge import texture_purge
from x86_memory_level import memory_level
from x86_face_access import face_access
from x86_scrap_manager import scrap_manager
from x86_cell_eviction import cell_eviction
from x86_cell_process import cell_process
from x86_cell_effects import cell_effects
from x86_cell_middle_low import cell_middle_low
from x86_background_ref import background_ref
from x86_shadow_graph import shadow_graph
from x86_portal_lifetime import portal_lifetime
from x86_interface_checks import interface_checks
from x86_nvapi import nvidia_probe
from x64_triangle import port_triangle
from x64_clamped_acos import port_clamped_acos
from x64_vector_checks import port_vector_checks
from x64_mesh_normals import port_mesh_normals
from x64_quaternion_matrix import port_quaternion_matrix
from x64_axis_angle import port_axis_angle
from x64_quat_normalize import port_quat_normalize
from x64_havok_inverse import port_havok_inverse
from x64_ragdoll import port_ragdoll
from x64_hk_text import port_hk_text
from x64_hk_pack import port_hk_pack
from x64_hk_layout import port_hk_layout
from x64_hk_relocations import port_relocations
from x64_hk_offset import port_hk_offset
from x64_hk_ptr_lookup import port_hk_ptr_lookup
from x64_hk_writers import port_hk_writers
from x64_hk_hull_diagnostics import port_hk_hull_diagnostics
from x64_hk_buffered import port_hk_buffered
from x64_hk_array_writer import port_array_writer
from x64_hk_deep import port_hk_deep
from x64_hk_platform import port_hk_platform
from x64_hk_members import port_hk_members
from x64_hk_string_calls import port_hk_string_calls
from x64_hk_tagged import port_hk_tagged
from x64_hk_compare import port_hk_compare
from x64_hk_stats import port_hk_stats
from x64_hk_stat_size import port_stat_size
from x64_hk_reset import port_hk_reset
from x64_hk_tracer import port_hk_tracer
from x64_hk_free_lists import port_free_lists
from x64_hk_large import port_large
from x64_hk_owner import port_free_owner
from x64_hk_pages import port_pages
from x64_hk_locks import port_locks
from x64_hk_sweep import port_sweep
from x64_hk_router_users import port_router_users
from x64_hk_archive import port_archive
from x64_hk_snapshot import port_world_snapshot
from x64_hk_system import port_physics_system
from x64_hk_entry import port_serialized_entry
from x64_hk_endian import port_contact_endian
from x64_hk_pending import port_contact_pending
from x64_hk_contact_load import port_contact_load
from x64_hk_atom import port_contact_atom
from x64_hk_tim import port_contact_tim
from x64_hk_pair import port_contact_pair
from x64_hk_agent_track import port_agent_track
from x64_hk_union_find import port_union_find
from x64_hk_island_split import port_island_split
from x64_hk_constraint_owner import port_constraint_owner
from x64_hk_runtime_storage import port_runtime_storage, port_memory_fill, port_memory_copy
from x64_hk_job_wait import port_job_wait
from x64_hk_job_lock import port_job_lock
from x64_hk_job_thread import port_job_thread
from x64_hk_job_handles import port_job_handles
from x64_hk_job_dispatch import port_job_dispatch
from x64_hk_job_pool import port_job_pool
from x64_hk_mt import port_mt_system
from x64_hk_queries import port_job_queries
from x64_hk_job_insert import port_job_insert
from x64_hk_dynamics import port_dynamics
from x64_hk_sector import port_sector
from x64_hk_commands import port_commands
from x64_hk_process_input import port_process_input
from x64_hk_toi import port_toi
from x64_hk_binding import port_binding
from x64_hk_process_agent import port_process_agent
from x64_hk_transformed import port_transformed
from x64_hk_relative import port_relative_transform
from x64_hk_interpolate import port_interpolate
from x64_hk_child_input import port_child_input
from x64_hk_move import port_move
from x64_hk_feature_cache import port_feature_cache
from x64_hk_flip_input import port_flip_input
from x64_hk_bvtree import port_bv_tree
from x64_hk_tree_callers import port_tree_callers
from x64_hk_agent_entries import port_agent_entries
from x64_hk_child_track import port_child_track
from x64_hk_child_time import port_child_time
from x64_hk_child_filter import port_child_filter
from x64_hk_grow_refs import port_grow_refs
from x64_hk_grow_ptrs import port_grow_ptrs
from x64_hk_indent import port_indent
from x64_hk_summary import port_summary
from x64_hk_by_type import port_by_type
from x64_hk_details import port_details
from x64_hk_frames import port_frames
from x86_scene_passes import port_scene_passes
from x86_scene_bounds import port_scene_bounds
from x86_point_zero import port_point_zero
from x86_doors import port_doors
from x86_property_reads import port_property_reads
from x86_material import port_material
from x86_colors import port_colors
from x86_light_colors import port_light_colors
from x86_scene_equal import port_scene_equal
from x86_equal_four import port_four
from x86_key_equal import port_key_equal
from x86_position_curves import port_position_curves
from x86_gamebryo_moves import port_gamebryo_moves
from x86_hk_mesh_growth import port_mesh_growth
from x86_hk_splice import port_splice
from x86_hk_viewer_arrays import port_viewer_arrays
from x86_hk_edge_reserve import port_edge_reserve
from x86_hk_hull_buffers import port_hull_buffers
from x86_hk_hull_geometry import port_hull_geometry
from x86_hk_hull_owners import port_hull_owners
from x86_hk_hull_view import port_hull_view
from x86_hk_centroid import port_centroid
from x86_hk_mass import port_mass, port_limits
from x86_warning import port_warning, startup_warnings
from x86_form_reads import port_form_reads
from x86_bool_settings import port_bool_settings, port_save_debug
from x86_start_cell import cell_lookup, port_start_cell
from x86_cell_placement import cell_placement
from x86_start_grid import port_grid_start
from x86_start_files import port_start_files
from x86_cell_scripts import port_cell_scripts
from x86_sort_lists import sort_lists
from x86_compile_lists import compile_lists
from x86_default_objects import default_objects
from x86_sound_settings import sound_settings
from x86_sound_lookup import sound_lookup
from x86_random_sound import random_sound
from x86_field_owners import field_owners
from x86_topic_setup import topic_setup
from x86_bad_forms import bad_forms
from x86_faction_start import faction_start
from x86_progression_start import progression_start
from x86_compile_nav import compile_nav
from x86_package_start import package_start
from x86_display_start import display_start
from x86_wind_start import wind_start
from x86_material_start import material_start, material_lifecycle
from x86_particle_manager import particle_manager
from x86_queued_model import queued_model
from x86_model_paths import model_paths
from x86_emitter_slots import emitter_slots
from x86_emitter_lifetime import emitter_lifetime
from x86_multi_emitter import multi_emitter
from x86_master_particle import master_particle
from x86_animation_clocks import animation_clocks
from x86_combat_gravity import combat_gravity
from x86_process_lifetime import process_lifetime
from x86_frame_followers import frame_followers
from x86_process_receivers import process_receivers
from x86_frame_fov import frame_fov
from x86_particle_cache import particle_cache
from x86_frame_receivers import frame_receivers
from x86_frame_fader import frame_fader
from x86_rendered_selection import rendered_selection
from x86_rendered_transition import rendered_transition
from x86_reference_owner import reference_owner
from x86_world_noise import world_noise
from x86_texture_image import texture_image
from x86_encounter_level import encounter_level
from x86_map_space import map_space
from x86_footsteps import footsteps
from x86_package_location import package_location
from x86_package_doors import package_doors
from x86_face_dimensions import dimensions as face_dimensions
from x86_actor_factions import actor_factions
from x86_face_texture import face_texture
from x86_face_path import face_path
from x86_ref_orientation import orientation
from x86_reference_script import reference_script
from x86_inventory_temp import inventory_temp
from x86_script_locals import script_locals
from x86_radio_stations import radio_stations
from x86_pending import pending_references
from x86_radio_signals import radio_signals
from x86_radio_playback import radio_playback
from x86_audio_clock import audio_clock
from x86_sound_handles import sound_handles
from x86_audio_listener import audio_listener
from x86_string_format import string_format
from x86_hud_messages import hud_messages
from x86_tile_truth import tile_truth
from x86_scene_calls import property_updates
from x86_ni_allocation import ni_allocation
from x86_bounded_copy import bounded_copy
from x86_radio_dialogue import radio_dialogue
from x86_radio_receivers import radio_receivers
from x86_media_playback import media_playback
from x86_radio_selection import radio_selection
from x86_radio_creation import radio_creation
from x86_radio_activation import radio_activation
from x86_radio_pipboy import radio_pipboy
from x86_media_open import media_open
from x86_radio_access import radio_access
from x86_power import power
from x86_subtitle_options import subtitle_options
from x86_subtitle import subtitle
from x86_topic_result import topic_result
from x86_station_registry import station_registry
from x86_default_topics import default_topics
from x86_radio_task import radio_task
from x86_station_path import reference_distance, station_path
from x86_door_search import door_search
from x86_startup_accessors import startup_accessors
from x86_particle_modifier import particle_modifier
from x86_controller_targets import controller_targets
from x86_particle_pools import particle_pools
from x86_particle_types import particle_types
from x86_particle_factories import particle_factories
from x86_particle_cleanup import particle_cleanup
from x86_specular_property import specular_property
from x86_vertex_color import vertex_color
from x86_string_palette import string_palette
from x86_key_release import key_release
from x86_bool_keys import bool_keys
from x86_key_io import key_io
from x86_bool_data import bool_data
from x86_legacy_animation import legacy_animation
from x86_anim_notes import anim_notes
from x86_ik_notes import ik_notes
from x86_interpolator import interpolator
from x86_key_channels import key_channels
from x86_bool_interp import bool_interp
from x86_key_ranges import key_ranges
from x86_float_interp import float_interp
from x86_blend_weights import blend_weights
from x86_blend_loaders import blend_loaders
from x86_blend_point import blend_point
from x86_blend_rotation import blend_rotation
from x86_blend_color import blend_color
from x86_blend_transform import blend_transform
from x86_blend_tread import blend_tread
from x86_tread_track import tread_track
from x86_spline_data import spline_data
from x86_spline_interpolators import spline_interpolators
from x86_color_data import color_data
from x86_color_interpolator import color_interpolator
from x86_accum_math import accum_math
from x86_accum_blend import accum_blend
from x86_position_io import position_io
from x86_position_data import position_data
from x86_position_vats import position_vats
from x86_position_interp import position_interp
from x86_rotation_io import rotation_io
from x86_rotation_fill import rotation_fill
from x86_rotation_data import rotation_data
from x86_rotation_sample import rotation_sample
from x86_rotation_interp import rotation_interp
from x86_transform_data import transform_data
from x86_transform_interp import transform_interp
from x86_stream_link_reads import stream_link_reads
from x86_controller_io import controller_io
from x86_processor_callbacks import processor_callbacks
from x86_sequence_helper import sequence_helper
from x86_text_keys import text_keys
from x86_light_types import light_types
from x86_light_lifecycle import light_lifecycle
from x86_light_controllers import light_controllers
from x86_light_color_loader import light_color_loader
from x86_material_color_loader import material_color_loader
from x86_extra_controllers import extra_controllers
from x86_transform_controller import transform_controller
from x86_range_node import range_node
from x86_loading_query import loading_query
from x86_save_manager import save_manager
from x86_console_visible import console_visible
from x86_script_cache import script_cache
from x86_frame_services import frame_services
from x86_menu_timers import menu_timers
from x86_menu_requests import menu_requests
from x86_queue_predicate import queue_predicate
from x86_idle_timer import idle_timer
from x86_sleep_wait import sleep_wait
from x86_tes_tags import tes_tags
from x86_animation_settings import port_animation_settings
from x86_float_literals import port_float_literals
from x86_identity import port_identities
from x86_package import port_package
from x86_actor_stop import port_actor_stop
from x86_destination import port_destination
from x86_path_save import port_path_save
from x86_actor_lock import port_actor_lock
from x86_request_origin import port_request_origin
from x86_actor_cache import port_actor_cache
from x86_actor_radius import port_actor_radius
from x86_actor_flags import port_actor_flags
from x86_actor_callbacks import port_actor_callbacks
from x86_actor_skills import port_actor_skills
from x86_npc_class import port_npc_class
from x86_form_stream import port_form_stream
from x86_stream_reads import port_stream_reads
from x86_system_file import system_file
from x86_ni_stricmp import ni_stricmp
from x86_tga_rows import tga_rows
from x86_dds_formats import dds_formats
from x86_image_readers import image_readers
from x86_palette import palette
from x86_pixel_converters import pixel_converters
from x86_detection import port_detection
from x86_program_flow import port_program_flow
from x86_hk_pack_reserve import port_pack_reserve
from x64_hk_constraint_array import port_constraint_array
from x64_hk_constraint_info import port_constraint_info
from x64_hk_resources import port_hk_resources
from x64_hk_classes import port_hk_classes
from x64_hk_attributes import port_hk_attributes
from x64_startup_crt import port_crt, port_win32_string_calls
from x64_animation_keys import port_keys
from x64_startup_settings import port_settings
from x64_startup_files import port_files
from x64_startup_scene import port_fixed_strings, port_scene
from x64_startup_memory import port_memory
from x64_startup_sdm import port_sdm
from x64_startup_nistream import port_nistream
from x64_game_settings import port_game_settings
from x64_game_values import port_game_values
from x64_calendar import port_calendar
from x64_accessors import port_accessors
from x64_combat import port_combat
from x64_actions import port_actions
from x64_goals import port_goals
from x64_strategies import port_strategies
from x64_plans import port_plans
from x64_startup_havok import port_havok_memory
from x64_startup_lifecycle import port_lifecycle
from x64_startup_movies import port_movies
from x64_startup_audio import port_audio
from x64_startup_random import port_random
from x64_startup_tes_files import port_tes_files
from x64_startup_tes_cells import port_tes_cell
from x64_startup_tiles import port_tiles
from x64_startup_sky import port_sky
from x64_startup_tasks import port_tasks
from x64_startup_ai import port_ai
from x64_startup_tasklets import port_tasklets
from x64_startup_paths import port_paths
from x64_startup_obstacles import port_obstacles
from x64_startup_animation import port_animation
from x64_startup_loading import port_loading
from x64_startup_render_cleanup import port_render_cleanup
from x64_startup_grid import port_grid
from x64_startup_controls import port_controls
from x64_menu_query_bindings import port_loading_menu_query


SOURCE_SUFFIXES = {'.c', '.cpp', '.h', '.hpp', '.inl'}

# These checks describe the layout of the retail PC executable. In particular,
# most of the declarations are views of a 32-bit object, not complete classes.
# The original checks still run when compiling the original tree for x86.
LAYOUT_TOKEN = r'\b(?:sizeof|offsetof|__builtin_offsetof|__alignof|alignof|FIELD_OFFSET)\s*\('
LAYOUT_TYPEDEF = re.compile(r'(?m)^[ \t]*(?:typedef\s+char\b|typedef\s+FNVAssert\s*<)[^;{}#]+;')
LAYOUT_MACRO = re.compile(r'(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*ASSERT(?:_I)?\([^\r\n]*?\))'
                          r'(?:[^\n\\]|\\[^\n]|\\\n)*')
LAYOUT_STATIC_ASSERT = re.compile(r'(?m)^[ \t]*static_assert\s*\([^;{}]+;')
LAYOUT_ENUM = re.compile(r'(?m)^[ \t]*enum\s*\{[^;{}]+1\s*/\s*\([^;{}]+\}\s*;')

# MSVC x64 requires size_t in both ordinary and placement allocation signatures.
ALLOC_SIZE = re.compile(r'(\boperator\s+(?:new(?:\s*\[\s*\])?\s*\(\s*|'
                        r'delete(?:\s*\[\s*\])?\s*\(\s*void\s*\*\s*\w*\s*,\s*))'
                        r'(?:unsigned(?:\s+(?:int|__w64))?|__size32|uint32_t|[A-Za-z_0-9]*[Ss]ize_?[Tt0-9][A-Za-z_0-9]*|Y2|Q3|TS4)\b'
                        r'(?!\s+(?:long|short|char)|\s*::)')
SIZE_TYPEDEF = re.compile(r'(?m)^([ \t]*)typedef\s+(?:unsigned(?:\s+(?:int|__w64))?|uint32_t)\s+'
                          r'(size_t|hk_size_t)\s*;')
X86_PADDING = re.compile(r'(?m)^[ \t]*(?:unsigned\s+)?char\s+\w+\s*\[\s*'
                         r'(?:0x[0-9a-fA-F]+|\d+)\s*-\s*sizeof\s*\([^\n]+?\)\s*\]\s*;')

# The declarations in the matched sources spelled the VC9 32-bit size_t out as
# unsigned int. These names have fixed, documented signatures in the x64 CRT.
CRT_SIZE_PARAMS = (
    'memcpy', 'memmove', 'memset', 'memcmp', 'memchr', 'memcpy_s', 'memmove_s',
    'wmemchr', 'wmemcmp', 'wmemcpy_s', 'wmemmove_s', 'wmemset',
    'strcpy_s', 'strncpy_s', 'strcat_s', 'strncat_s', 'strncmp', '_strnicmp', '_strlwr_s',
    '_strupr_s', 'strnlen', 'strnlen_s', 'sprintf_s', 'vsprintf_s', 'vsnprintf',
    '_snprintf', '_snprintf_s', '_vsnprintf', '_vsnprintf_s', 'fread', 'fwrite',
    '_splitpath_s', '_makepath_s', '_alloca', 'malloc', 'calloc', 'realloc',
)
CRT_DECL = re.compile(
    r'(?m)(^[ \t]*(?:(?:extern\s+"C"|extern|inline|static|__declspec\([^\n]*?\))\s+)*'
    r'(?:const[ \t]+)?(?:void|int|unsigned(?:[ \t]+int)?|char|wchar_t|long|size_t|errno_t)\b'
    r'[\s*]*(?:__cdecl\s+)?)(\b(?:' + '|'.join((*CRT_SIZE_PARAMS, 'strlen', 'wcslen')) + r')\b)'
    r'(\s*\([^;{}]*?\))(?=[ \t]*(?:throw\s*\(\s*\)\s*)?;)'
)

RDTSC = re.compile(r'(?m)^([ \t]*)__asm\s*\{\s*rdtsc\s+mov\s+dword\s+ptr\s*'
                   r'\[\s*([A-Za-z_]\w*)\s*\]\s*,\s*eax\s*\}')
SYSTEM_INCLUDE = re.compile(r'(?mi)^[ \t]*#[ \t]*include[ \t]+[<"](?:windows|winnt|windef|winbase|'
                            r'winuser|winioctl|winsock2?|intrin|d3d9|dsound)\.h[>"]')
CPP_TOKENS = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\''
    r'|\bnamespace\s+([A-Za-z_]\w*)\s*\{|\{|\}', re.S,
)
FREE_OPERATOR = re.compile(
    r'(?m)^[ \t]*(?:(?:inline|__forceinline|static|extern(?:[ \t]+"C")?|__cdecl)\s+)*'
    r'void\s*\*?\s*(?:__cdecl\s+)?operator\s+(new|delete)\s*(\[\])?\s*'
    r'\(([^;{}]*)\)[ \t]*(?:throw\s*\(\s*\))?\s*([;{])'
)
ARRAY_NEW = re.compile(r'\bnew\s+([A-Za-z_][\w: \t]*?(?:\s*\*)?)\s*\[([^\n;\]]+)\]')
ARRAY_DELETE = re.compile(r'(?m)^([ \t]*)delete\s*\[\s*\]\s*([^;]+);')


def namespace_blocks(source):
    stack = []
    for token in CPP_TOKENS.finditer(source):
        if token[1]:
            stack.append((token[1], token.end()))
        elif token[0] == '{':
            stack.append((None, token.end()))
        elif token[0] == '}' and stack:
            name, start = stack.pop()
            if name:
                yield name, start, token.start()


def port_namespace_allocators(source):
    # VC9's namespace declarations for global new/delete were used to reproduce
    # the original object. The only nontrivial local definitions are custom
    # array allocators. Keep their allocator when rewriting their call sites.
    changes = []
    arrays = defaultdict(set)
    if not FREE_OPERATOR.search(source):
        return source
    blocks = tuple(namespace_blocks(source))
    for match in FREE_OPERATOR.finditer(source):
        # Class bodies are nested brace scopes. Only handle declarations and
        # definitions at namespace scope.
        scopes = [(name, start, end) for name, start, end in blocks if start <= match.start() < end]
        if not scopes:
            continue
        namespace, start, _ = max(scopes, key=lambda scope: scope[1])
        if sum(1 if token[0] == '{' or token[1] else -1 for token in
               CPP_TOKENS.finditer(source, start, match.start())
               if token[1] or token[0] in ('{', '}')) != 0:
            continue
        kind, brackets, params, ending = match.groups()
        if brackets and ending == '{':
            name = 'allocateArrayBytes' if kind == 'new' else 'releaseArrayBytes'
            arrays[namespace].add(kind)
            line_end = source.index('(', match.start(), match.end())
            keyword = source.index('operator', match.start(), line_end)
            changes.append((keyword, line_end, name))
            continue
        end = match.end()
        if ending == '{':
            body = re.match(r'[^{}]*\}', source[end:])
            if not body:
                continue
            code = body[0][:-1].strip()
            if not (kind == 'delete' and not code or
                    kind == 'new' and ',' in params and re.fullmatch(r'return\s+\w+\s*;', code)):
                continue
            end += body.end()
        changes.append((match.start(), end, '\n' * source[match.start():end].count('\n')))

    for namespace, start, end in blocks:
        if namespace not in arrays:
            continue
        if 'delete' in arrays[namespace]:
            release = 'releaseArrayBytes'
        elif namespace in {'fnv_00c44980', 'fnv_00c45b20', 'fnv_00c57d70',
                           'fnv_00c584a0', 'fnv_00c58f00', 'fnv_00c5a0f0'}:
            release = '[](void* p) { reinterpret_cast<::MemoryManager&>(g_memoryManager).Deallocate(p); }'
        else:
            # These definitions allocate only trivial arrays. Their
            # deallocation is handled by other engine functions.
            release = 'fnv_x64::trivial_array_cleanup'
        if 'new' in arrays[namespace]:
            for match in ARRAY_NEW.finditer(source, start, end):
                changes.append((match.start(), match.end(),
                                f'fnv_x64::allocate_array<{match[1]}>({match[2]}, allocateArrayBytes, {release})'))
        if 'delete' in arrays[namespace] or namespace == 'fnv_00c45b20':
            for match in ARRAY_DELETE.finditer(source, start, end):
                changes.append((match.start(), match.end(),
                                f'{match[1]}fnv_x64::release_array({match[2]}, {release});'))
    for start, end, replacement in sorted(set(changes), reverse=True):
        source = source[:start] + replacement + source[end:]
    return '#include "fnv_x64_arrays.h"\n' + source if arrays else source


def replace_layout_check(match):
    check = match[0]
    if not re.search(LAYOUT_TOKEN, check) and not re.search(r'\(\(\w+\*\)0\)->', check):
        return check
    if check.lstrip().startswith('typedef') and '?' not in check:
        return check
    return '\n' * check.count('\n')


def replace_layout_macro(match):
    # Preserve the original line count for compiler diagnostics, including
    # macros spanning more than one physical line.
    definition = match[0]
    body = definition.split(match[1], 1)[1].replace('\\\n', ' ').lstrip()
    if not body.startswith(('typedef ', 'static_assert(')):
        return definition
    return '#define ' + match[1] + ' static_assert(true, "x86 layout check")' + '\n' * definition.count('\n')


def replace_crt_declaration(match):
    prefix, name, parameters = match.groups()
    if name in {'strlen', 'wcslen', 'fread', 'fwrite', 'strnlen', 'strnlen_s'}:
        prefix = re.sub(r'\bunsigned(?:[ \t]+int)?\b', 'size_t', prefix)
    if name in {'memset', 'memchr', 'wmemchr', 'wmemset'}:
        # Only the last parameter is a size. "unsigned char" in the
        # character/value argument must not be widened.
        opening, count = parameters.rsplit(',', 1)
        parameters = opening + ',' + re.sub(r'\bunsigned(?:[ \t]+int)?\b', 'size_t', count)
    else:
        parameters = re.sub(r'\bunsigned(?:[ \t]+int)?\b(?![ \t]+(?:char|short|long)\b)', 'size_t', parameters)
    return prefix + name + parameters


def replace_alloc_size(match):
    if match.string[match.end():].lstrip().startswith((')', ',')):
        # The token may be an unnamed type or the argument in an ordinary
        # call. The common unnamed primitive and typedef spellings are types.
        if not re.match(r'^(?:unsigned\b|__size32\b|uint32_t\b|[A-Za-z_0-9]*[Ss]ize_?[Tt]\b|Y2\b|Q3\b|TS4\b)',
                        match[0][len(match[1]):]):
            return match[0]
    return match[1] + 'size_t'


def port_assembly(source, relative):
    source = RDTSC.sub(lambda m: m[1] + m[2] + ' = static_cast<unsigned int>(__rdtsc());'
                       + '\n' * m[0].count('\n'), source)
    source = re.sub(r'(?m)^[ \t]*__asm\s*\{\s*vector_start:\s*\}', '', source)
    source = re.sub(r'__asm\s*\{\s*fld\s+fValue\s+fistp\s+iValue\s*\}',
                    'iValue = fnv_FloatToInt(fValue);', source)
    if relative == 'src/fallout_shared/tesobjectweap.cpp':
        source = '#include "fnv_asm_helpers.h"\n' + source
        return re.sub(r'__asm\s*\{\s*fld\s+fRadians\s+fsincos\s+fstp\s+c\s+fstp\s+s\s*\}',
                      'fnv_SinCos(fRadians, s, c);', source)
    if relative == 'src/fallout/ai/actorpackage.cpp':
        source = source.replace('void TESPackage::AddRef()', 'unsigned int TESPackage::AddRef()')
        return source.replace('__asm mov eax, newRefCount', 'return newRefCount;')
    if relative == 'include/TESPackage.h':
        return source.replace('    void AddRef();', '    unsigned int AddRef();')
    if relative == 'include/Actor.h':
        return source.replace('virtual void Unk_108(void);', 'virtual float Unk_108(void);')
    if relative == 'src/fallout/magic/magicshaderhiteffect.cpp':
        return re.sub(r'static_cast<Actor\*>\(pTarget\)->Unk_108\(\);\s*__asm fstp multiplier',
                      'multiplier = static_cast<Actor*>(pTarget)->Unk_108();', source)
    if relative == 'src/fallout_shared/tescreature.cpp':
        source = source.replace('void SaveCreatureSounds();', 'void SaveCreatureSounds(CreatureSounds*);')
        return re.sub(r'__asm\s*\{\s*mov\s+ecx,\s*sounds\s+call\s+SaveCreatureSounds\s*\}',
                      'SaveCreatureSounds(sounds);', source)
    if relative == 'src/fallout_shared/creaturesounds.cpp':
        return source + '''
extern "C" void SaveCreatureSounds(CreatureSounds* sounds)
{
    static_cast<FUN_005f03a0_shell*>(sounds)->ProcessEntries_005f03a0();
}
'''
    if relative == 'src/bssystemutilities/bsdiscbootsystemutility.cpp':
        source = source.replace('void BSDiscBootSystemUtility_ResetVtable();',
                                'void BSDiscBootSystemUtility_ResetVtable(BSDiscBootSystemUtility*);')
        return re.sub(r'__asm\s*\{\s*mov\s+ecx,\s*this\s+call\s+BSDiscBootSystemUtility_ResetVtable\s*\}',
                      'BSDiscBootSystemUtility_ResetVtable(this);', source)
    if relative == 'src/staging/blk_00ae0000_od.cpp':
        return source + '''
extern "C" void BSDiscBootSystemUtility_ResetVtable(void* utility)
{
    static_cast<FUN_00af3a80_Class*>(utility)->InitPointer();
}
'''
    if relative == 'src/staging/blk_00520000_od.cpp':
        return re.sub(
            r'__asm\s*\{[^{}]*call NiObject::LockFreeMap_TESObjectREFR_NiPointer_QueuedReference_LockFreeMapInterface_RemoveAt_00528ce0\s*\}',
            '''using Slot9 = NiObject* (*)(NiObject*, int, int);
    const auto table = *reinterpret_cast<Slot9**>(m_obj);
    const auto remove = &NiObject::LockFreeMap_TESObjectREFR_NiPointer_QueuedReference_LockFreeMapInterface_RemoveAt_00528ce0;
    (reinterpret_cast<NiObject*>(this)->*remove)(table[9](m_obj, arg, arg));''', source)
    if relative == 'src/fallout/magic/bhktelekinesislistener_o2_variant.cpp':
        return re.sub(
            r'__declspec\(naked\) void\* __fastcall (\w+)\((hkp\w+)\*, void\*, unsigned int\)\s*'
            r'\{\s*__asm\s*\{\s*sub ecx, [48]\s+jmp bhkTelekinesisListener::Destroy\s*\}\s*\}',
            r'''void* \1(\2* listener, unsigned int flags)
{
    return static_cast<bhkTelekinesisListener*>(listener)->Destroy(flags);
}''', source)
    if relative.endswith('/hkpswepttransformdisplayviewer.cpp'):
        listeners = {
            '8': 'hkProcess', '28h': 'hkpEntityListener',
            '2ch': 'hkpWorldPostSimulationListener', '20h': 'hkpPhysicsContextWorldListener',
        }
        return re.sub(
            r'__declspec\(naked\) void (\w+)\(\)\s*\{\s*__asm\s*\{\s*sub ecx, (\w+)\s*\}'
            r'\s*__asm\s*\{\s*jmp DeleteSweptTransformViewer\s*\}\s*\}',
            lambda m: f'''void* {m[1]}({listeners[m[2]]}* listener, unsigned int flags)
{{
    return DeleteSweptTransformViewer(static_cast<hkpSweptTransformDisplayViewer*>(listener), nullptr, flags);
}}''', source)
    return source


_ATOMIC_NAME = r'Interlocked(?:Increment|Decrement|CompareExchange|ExchangeAdd)'
_ATOMIC_IMPORT = re.compile(
    r'(?m)(?:^|(?<=;))[ \t]*(?:extern "C" )?(?:__declspec\(\w+\) )*'
    r'(?:long|LONG|int) (?:__declspec\(dllimport\) )?__stdcall\s+' + _ATOMIC_NAME +
    r'\s*\([^;{}]*?\)\s*(?:throw\(\))?;')
_ATOMIC_USE = re.compile(r'(?<![\w"])' r'(?:fnv_00a41660::)?(' + _ATOMIC_NAME + r')\b(?!")')


def port_pathing_location_default(source, relative):
    # The matching recipe retains its original 006DCBB0 body and VC9 identity.
    # Both native targets use the existing typed default symbol, not a raw vtable.
    if relative == 'src/staging/blk_006a0000_od.cpp':
        placeholder = 'PathingLocation::PathingLocation()\n{}\n'
        if source.count(placeholder) != 1:
            raise ValueError('Expected the single legacy empty PathingLocation default')
        return source.replace(placeholder, '', 1)
    if relative == 'src/fallout_shared/tesobjectrefr.cpp':
        raw_default = '''extern int DAT_0102583c;
void __fastcall _ref_006815c0(void* pThis);

// @fnv 0x006dcbb0
// src: GUESS 0x006dcbb0 (confidence: low)
// pdb: PathingLocation::PathingLocation | PathingLocation.obj | debug, call graph, medium
PathingLocation* __fastcall TESObjectREFR_UpdateState_006dcbb0(PathingLocation* pThis)
{
    *(int**)pThis = &DAT_0102583c;
    (fnv_006dcbb0::_ref_006815c0)(&pThis->Location);
    *(float*)((char*)&pThis->Location + 0) = 3.4028234663852886e+38f;
    *(float*)((char*)&pThis->Location + 4) = 3.4028234663852886e+38f;
    *(float*)((char*)&pThis->Location + 8) = 3.4028234663852886e+38f;
    pThis->pCell = 0;
    pThis->pWorldSpace = 0;
    pThis->usTriangle = 0xFFFF;
    pThis->iCellKey = 0xDEADDEAD;
    pThis->pNavMesh = 0;
    pThis->pNavMeshes = 0;
    pThis->uiFlags = 0;
    return pThis;
}
}  // namespace fnv_006dcbb0
'''
        typed_default = '''}  // namespace fnv_006dcbb0

// @fnv 0x006dcbb0
// Existing original defaults; C++ constructs the vtable and NiPoint3.
PathingLocation::PathingLocation()
{
    Location.x = 3.4028234663852886e+38f;
    Location.y = 3.4028234663852886e+38f;
    Location.z = 3.4028234663852886e+38f;
    pCell = nullptr;
    pWorldSpace = nullptr;
    usTriangle = 0xFFFF;
    iCellKey = 0xDEADDEADu;
    pNavMesh = nullptr;
    pNavMeshes = nullptr;
    uiFlags = 0;
}
'''
        if source.count(raw_default) != 1:
            raise ValueError('Expected the single original 0x006DCBB0 PathingLocation default')
        return source.replace(raw_default, typed_default, 1)
    return source


def port_menu_getclass_ownership(source, relative):
    # Matching recipes 0490/0501 own these virtual getters. The header
    # units still own their other methods; only omit the repeated bodies.
    if relative == 'src/fallout/interface/menus/repairmenu_h_unit.cpp':
        cls, pc, result = 'RepairMenu', '007b54b0', 'kGetClassValue'
        next_pc, args = '007b54c0', 'int tileID, Tile* tile'
        if (source.count('static const int kGetClassValue = 1035;') != 1
                or source.count('kGetClassValue') != 2):
            raise ValueError('Unexpected RepairMenu class-ID constant')
    elif relative == 'src/fallout/interface/menus/statsmenu.h':
        cls, pc, result = 'StatsMenu', '0071f660', '1003'
        next_pc, args = '0071fa50', 'int id, Tile* tile'
    else:
        return source

    marker = f'// @fnv 0x{pc}\n'
    getter = f'{marker}int {cls}::GetClass()\n{{\n    return {result};\n}}\n'
    next_marker = f'// @fnv 0x{next_pc}\n'
    neighbor = f'{next_marker}void {cls}::AssignTileByID({args})\n'
    if (source.count(f'#include "../../../../include/{cls}.h"') != 1
            or source.count(marker) != 1 or source.count(next_marker) != 1
            or len(re.findall(rf'\b{cls}\s*::\s*GetClass\s*\(', source)) != 1
            or source.count(getter + '\n' + neighbor) != 1):
        raise ValueError(f'Unexpected {relative}: repeated class-ID getter layout')
    return source.replace(getter, '\n' * getter.count('\n'), 1)


def port_duplicate_variant_getters(source, relative):
    # Matching manifest recipes 1613 and 2665 own these bodies. Only the
    # native copies in variant recipes 1614 and 2666 are redundant. Leave
    # the separate declarations, original matched sources and all other
    # methods alone. Re-review either source if its scopes or owners change.
    if relative == 'src/gamebryo2.2/corelibs/niparticle/nipsysgravityfieldmodifier_od_variant.cpp':
        source_sha = '28ee981bc80d4a23a2dca7a2c4189c3fc7066c63ff8657c86ba97102033a2617'
        body_sha = 'ce4ba6decb64925d18b30a9651d7d68661bc027c94585c56454bd92710e7ae18'
        start = ('// @fnv 0x00c2a9b0\n// src: COMMUNITY 0x00c2a9b0\n'
                 'const void* __cdecl NiPSysGravityFieldModifier_GetRTTI()\n')
        after = '\nextern double DAT_01017cf8;\n'
    elif relative == 'src/staging/blk_00640000_od_ctx_variant.cpp':
        source_sha = '3ad3bc2e8b60b58cd19375d044fe87a5cc1af33b440144abd8b1018c1e2e8679'
        body_sha = 'f5b7d499804b7c2d8961fe88f339ceebae7a5fa3a7414565ad20299c59403451'
        start = ('// src: XBOX_PDB 0x0064bda0\n'
                 'int __thiscall FUN_0064bda0_Class::BSFaceGenAnimationData_GetCurrentExpression()\n')
        after = 'struct FUN_0040fbf0_lock\n'
    else:
        return source

    if (hashlib.sha256(source.encode('latin1')).hexdigest() != source_sha
            or source.count(start) != 1 or source.count(after) != 1):
        raise ValueError(f'Unexpected {relative}: duplicate getter source context')
    begin = source.index(start)
    end = source.index(after, begin + len(start))
    body = source[begin:end]
    if hashlib.sha256(body.encode('latin1')).hexdigest() != body_sha:
        raise ValueError(f'Unexpected {relative}: duplicate getter definition')
    return source[:begin] + '\n' * body.count('\n') + source[end:]


def port_duplicate_bone_class_address_getters(source, relative):
    # Canonical recipe 2856 owns original 0x00DFBC10. Only the three copied
    # native variant definitions are redundant; the canonical C-linkage
    # hkaBoneClass reference and distinct typed storage are not reconciled here.
    pins = {
        'src/staging/blk_00de0000_o2_gs_ehsc_nogs_noehsc_variant.cpp': (
            '92fe416000c61999ec71647da1e4802160cebe3c306f73eee6551007634d2c93',
            '095839d10be364b2ace40ca8229a9cde85221e65bb71b6bd0b8c7e87943c207e', 5),
        'src/staging/blk_00de0000_o2_gs_nogs_variant.cpp': (
            'c62097e24b0e4b42bac7c46ff53368ecbefe1068500c2928f323e81bc20dc0ec',
            '115fa7e698782148eb440c22fd78f45439e7ec77d69283b60ecfff9b670d4e15', 6),
        'src/staging/blk_00de0000_o2_gs_nogs_variant_rtm_variant.cpp': (
            'a1eb12f9458af4347072a6b4000c776fab720c42a92492e35e2d449a549b04d8',
            '115fa7e698782148eb440c22fd78f45439e7ec77d69283b60ecfff9b670d4e15', 6),
    }
    if relative not in pins:
        return source
    source_sha, body_sha, lines = pins[relative]
    before = ('extern "C" int hkaBoneClass; // src: XBOX_RETAIL_PDB '
              '0x0126b078 (old: DAT_0126b078/g_0126b078)\n')
    start = ('// @fnv 0x00dfbc10\n'
             '// src: GUESS 0x00dfbc10 (confidence: low)\n')
    after = ('struct CpuOpaque;\n'
             'extern CpuOpaque hkaAnnotationTrackAnnotationClass; // src: XBOX_RETAIL_PDB '
             '0x0126b0a8 (old: DAT_0126b0a8/g_0126b0a8)\n'
             'CpuOpaque* __cdecl Runtime_GetDAT0126b0a8Address();\n')
    if (hashlib.sha256(source.encode('latin1')).hexdigest() != source_sha
            or any(source.count(anchor) != 1 for anchor in (before, start, after))):
        raise ValueError(f'Unexpected {relative}: duplicate bone-class getter context')
    begin = source.index(start)
    end = source.index(after, begin + len(start))
    body = source[begin:end]
    if (not source[:begin].endswith(before) or body.count('\n') != lines
            or hashlib.sha256(body.encode('latin1')).hexdigest() != body_sha):
        raise ValueError(f'Unexpected {relative}: duplicate bone-class getter definition')
    return source[:begin] + '\n' * lines + source[end:]


def port_duplicate_native_self_and_rpm(source, relative):
    # Recipes 1796 and 2539 own these original PC members. Remove only
    # the three duplicate native variant definitions, not their class views,
    # other functions, or the matched sources used by the original build.
    pins = {
        'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer_ehsc_noehsc_full_variant.cpp': (
            '73428bfdb0df4d0b3a469e08555e590b593b11975700c540d8f7e715af06865e',
            '8cf14fd4721dfb9d2dbeefc2c613e363e54fc1179e944c574fc5e0df5c1ed2b3', False),
        'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer_ehsc_noehsc_variant.cpp': (
            'a0a9265003734fbdb037f6fee632366ffb482871c3fdb8ecbf40013c0d03ce33',
            '8cf14fd4721dfb9d2dbeefc2c613e363e54fc1179e944c574fc5e0df5c1ed2b3', False),
        'src/havok/physics/vehicle/hkpvehicleinstance_rtmfull_variant.cpp': (
            '98885239b0f1e5bc48e20f18d18dce59b43c4d973086f1eb81da133054d01cea',
            '5301d2a47833f21586a86d644c22869708bacca2f0b4e0b4693c1018e7e737da', True),
    }
    if relative not in pins:
        return source
    source_sha, body_sha, rpm = pins[relative]
    if rpm:
        body = ('// @fnv 0x00e370a0\n// src: HAVOK_SRC 0x00e370a0\n'
                'float CpuObject::hkpVehicleInstance_calcRPM()\n{\n    return value;\n}\n')
        before = '    float hkpVehicleInstance_calcRPM();\n};\n'
        after = '\nstruct Filtered\n'
    else:
        body = ('// @fnv 0x00e0f700\n// src: GUESS 0x00e0f700 (confidence: high)\n'
                'void* FUN_00e0f700_s::GetSelf_00e0f700(int dummy)\n{\n    return this;\n}\n')
        before = '    void* GetSelf_00e0f700(int dummy);\n};\n'
        after = 'struct S00e0c690_entry\n'
        if relative.endswith('_full_variant.cpp'):
            before += '\n'
            after = '\n' + after
    if (hashlib.sha256(source.encode('latin1')).hexdigest() != source_sha
            or source.count(body.splitlines(keepends=True)[0]) != 1
            or source.count(body) != 1 or body.count('\n') != 6
            or hashlib.sha256(body.encode('latin1')).hexdigest() != body_sha):
        raise ValueError(f'Unexpected {relative}: duplicate leaf source/definition')
    begin = source.index(body)
    end = begin + len(body)
    if (not source[:begin].endswith(before)
            or not source[end:].startswith(after)):
        raise ValueError(f'Unexpected {relative}: duplicate leaf neighbors')
    return source[:begin] + '\n' * body.count('\n') + source[end:]


def port_renderer_release_atomic(source, relative):
    # Original PC 00E6F9B0 uses the imported 32-bit InterlockedDecrement.
    # The native forced header already declares the SDK-backed intrinsic.
    # Keep the existing typed LONG counter, dispatch and ownership order;
    # do not redirect other imports or modify the matching variants.
    if relative != 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer.cpp':
        return source
    declaration = 'extern "C" __declspec(dllimport) long __stdcall fnv_InterlockedDecrement(long volatile*);'
    call = '        if (fnv_InterlockedDecrement(&obj->refCount) == 0) {'
    scope = 'static inline void PktReleaseItem(PktItem* item)\n'
    owner = '// @fnv 0x00e6f9b0\nbool __stdcall ReleaseOwnerItems(PktOwner* pOwner)\n'
    if (hashlib.sha256(source.encode('latin1')).hexdigest() !=
            '79a390a1dbcba2bfb71a9f93cdb202b7a46c36a24d945dfc949cea69d6750633'
            or source.count('fnv_InterlockedDecrement') != 2
            or any(source.count(anchor) != 1 for anchor in (declaration, call, scope, owner))
            or not source.index(scope) < source.index(call) < source.index(owner)):
        raise ValueError(f'Unexpected {relative}: renderer release atomic context')
    return source.replace(declaration, '', 1).replace(
        call, '        if (_InterlockedDecrement(&obj->refCount) == 0) {', 1)


def port_pathbuilder_borrowed_locations(source, relative):
    # PC BuildPath 006C8E10 uses original address getters 0048D150/006A9540
    # for the two embedded locations. Use the existing typed member lvalues
    # in this one function on both native ABIs; reads/mutations still touch
    # the actual borrowed request, never a copy or a fabricated wrapper.
    if relative != 'src/fallout_shared/pathfinding/pathbuilder.cpp':
        return source
    marker = '// @fnv 0x006c8e10\n'
    after = '// @fnv 0x006ca850\n'
    if (hashlib.sha256(source.encode('latin1')).hexdigest() !=
            'd0e1e06f4ce01d3fc1e7ae7eaae00f902981660041a5d176abb08da17817d0a5'
            or source.count(marker) != 1 or source.count(after) != 1):
        raise ValueError(f'Unexpected {relative}: BuildPath source context')
    begin = source.index(marker)
    end = source.index(after, begin + len(marker))
    body = source[begin:end]
    if (hashlib.sha256(body.encode('latin1')).hexdigest() !=
            '44e60cc86269f560b778c2096110b9c65c8376cf3e13c9ceb8f7f34abc963212'):
        raise ValueError(f'Unexpected {relative}: BuildPath definition')
    destination = '((PathingLocation*)((TESRecipe*)pRequest)->GetConditions())'
    calls = (
        ('pRequest->GetOffsetC().ResetLocation();', 'pRequest->Origin.ResetLocation();', 1),
        ('((PathingLocation&)pRequest->GetOffsetC())', 'pRequest->Origin', 3),
        (destination + '->', 'pRequest->Destination.', 2),
        (destination + '\n                ->', 'pRequest->Destination\n                .', 1),
        (destination + '\n            ->', 'pRequest->Destination\n            .', 1),
    )
    if any(body.count(old) != count for old, _, count in calls):
        raise ValueError(f'Unexpected {relative}: BuildPath receiver calls')
    result = body
    for old, new, count in calls:
        result = result.replace(old, new, count)
    if 'GetOffsetC' in result or 'GetConditions' in result or result.count('\n') != body.count('\n'):
        raise ValueError(f'Unexpected {relative}: BuildPath borrow result')
    return source[:begin] + result + source[end:]


def port_mesh_primitive_count_callers(source, relative):
    # Original E60CB0 is one int __cdecl(int, int) scalar provider. Its
    # E4A040 and E4A1D0 callers zero-extend the stored mode byte and pass
    # the signed count unchanged. Reconcile only these two native call
    # boundaries, keeping the matching raw declarations and storage intact.
    if relative == 'src/havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.cpp':
        whole = '58ac6c03237fb7937f29fce23469bfd64c78c9ed1b8fdc43add1b53bf612869b'
        begin = 'int __cdecl hkMeshPrimitiveUtil_calculateNumIndices(PrimitiveType type, int numPrims);\n'
        end = 'void __cdecl hkReferencedObject_lockAll() throw();\n'
        scope = '159cd09394ef2114fa619867aca302a60f1d61636706edadb5b964c932e5bb69'
        changes = (
            (begin, 'int __cdecl hkMeshPrimitiveUtil_calculateNumIndices(int type, int numPrims);\n'),
            ('hkMeshPrimitiveUtil_calculateNumIndices(cinfo.m_primitiveType, cinfo.m_numPrimitives)',
             'hkMeshPrimitiveUtil_calculateNumIndices(cinfo.m_primitiveType.m_kStorage, cinfo.m_numPrimitives)'),
        )
    elif relative == 'src/staging/blk_00e40000_o2.cpp':
        whole = '843841b6b5a66401c178661cc59e8175c7eeaf4f8ba708192d63107ec78e4b7b'
        begin = 'struct Ref { void FUN_00c90510(); };\n'
        end = 'extern "C" void hkArrayUtil__reserve(hkMemoryAllocator*,void*,int,int);\n'
        scope = 'f93438b8320d1f1a27c90b916231cb0fdb8407716edbdb81aff3025b4cfcbd3a'
        changes = (
            ('int hkMeshPrimitiveUtil_calculateNumIndices(unsigned char,int);',
             'int hkMeshPrimitiveUtil_calculateNumIndices(int,int);'),
            ('int hkMeshPrimitiveUtil_calculateNumIndices(unsigned char type,int numPrims);',
             'int hkMeshPrimitiveUtil_calculateNumIndices(int type,int numPrims);'),
        )
    else:
        return source
    if hashlib.sha256(source.encode('latin1')).hexdigest() != whole:
        raise ValueError('unexpected mesh primitive count caller source: ' + relative)
    if source.count(begin) != 1 or source.count(end) != 1:
        raise ValueError('unexpected mesh primitive count caller markers: ' + relative)
    lo = source.index(begin)
    hi = source.index(end, lo)
    body = source[lo:hi]
    if hashlib.sha256(body.encode('latin1')).hexdigest() != scope:
        raise ValueError('unexpected mesh primitive count caller scope: ' + relative)
    for old, new in changes:
        if body.count(old) != 1:
            raise ValueError('unexpected mesh primitive count caller spelling: ' + relative)
        body = body.replace(old, new, 1)
    if body.count('\n') != source[lo:hi].count('\n'):
        raise ValueError('unexpected mesh primitive count caller line count: ' + relative)
    return source[:lo] + body + source[hi:]


def port_hresult_scalar_callers(source, relative):
    # Existing original E89D50 is const char* __cdecl(unsigned int). The
    # verified scalar callers at E90340, E7D250, E7D390 and E68010 pass the
    # status dword unchanged and forward its borrowed pointer to existing
    # diagnostic calls. Preserve all other overloads, sinks and control flow.
    # The native signed long/HRESULT is 32-bit; conversion to unsigned int
    # preserves its bits. This does not validate renderer behavior.
    if relative == 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp':
        whole = '812b373f54fb189f8c5dd92d358838db7e2ddf92eb16c73e7ce294daa6637897'
        scopes = (
            ('const char* __cdecl GetD3DErrorString(long hr);\n', 'struct FnvRttiNode\n',
             'd9a57086dabe177c7ac79fd90bd329e2e5f6634b1ef1d8f2d51098ba10f84921', (
                ('const char* __cdecl GetD3DErrorString(long hr);',
                 'const char* __cdecl GetHResultName(unsigned int uiResult);', 1),
                ('GetD3DErrorString(hr)',
                 '::GetHResultName(static_cast<unsigned int>(hr))', 3),
             )),
        )
    elif relative == 'src/staging/blk_00e60000_o2.cpp':
        whole = '5da4214a4ebee41357ea62dcfb32bdc215eba3488625588ffab6c075f7a9e102'
        scopes = (
            ('const char* __cdecl NiDX9ErrorString(long hr);\n', 'namespace fnv_00e7d4e0 {\n',
             'cb980cb35a9adfab155eaeb518d54dc113292ba25b0ef3697efec91ffc22857e', (
                ('const char* __cdecl NiDX9ErrorString(long hr);',
                 'const char* __cdecl GetHResultName(unsigned int uiResult);', 1),
                ('NiDX9ErrorString(hr)',
                 '::GetHResultName(static_cast<unsigned int>(hr))', 1),
             )),
            ('// @fnv 0x00e7d390\n', 'struct IndexAllocator\n',
             '7a79e7d15ae0875ebf61b9d2f370fc4a3e68940ed0aa42bed1dc7bf641eb0d69', (
                ('NiDX9ErrorString(status)',
                 '::GetHResultName(static_cast<unsigned int>(status))', 1),
             )),
            ('namespace fnv_00e68010 {\n', 'extern const char DAT_010ed328[];\n',
             '52cab0924145699613fa752fe82c7a4a2a366b8d2bca1075da56fcd5b71ad4ae', (
                ('const char* GetErrorString(HRESULT hr);',
                 '', 1),
                ('GetErrorString(hr)',
                 '::GetHResultName(static_cast<unsigned int>(hr))', 1),
             )),
        )
    else:
        return source
    if hashlib.sha256(source.encode('latin1')).hexdigest() != whole:
        raise ValueError('unexpected HRESULT scalar caller source: ' + relative)
    for begin, end, scope, changes in scopes:
        if source.count(begin) != 1 or source.count(end) != 1:
            raise ValueError('unexpected HRESULT scalar caller markers: ' + relative)
        lo = source.index(begin)
        hi = source.index(end, lo)
        body = source[lo:hi]
        if hashlib.sha256(body.encode('latin1')).hexdigest() != scope:
            raise ValueError('unexpected HRESULT scalar caller scope: ' + relative)
        for old, new, count in changes:
            if body.count(old) != count:
                raise ValueError('unexpected HRESULT scalar caller spelling: ' + relative)
            body = body.replace(old, new, count)
        if body.count('\n') != source[lo:hi].count('\n'):
            raise ValueError('unexpected HRESULT scalar caller line count: ' + relative)
        source = source[:lo] + body + source[hi:]
    return source


def port_hresult_signed_const_callers(source, relative):
    # This runs after the existing E89D50 scalar and renderer atomic passes.
    # The eleven additional signed int/long/HRESULT status arguments have
    # proven original dword boundaries to the same existing const provider.
    # Keep every old declaration and guard/sink, add an earlier global
    # prototype on the same source line, and explicitly preserve status bits.
    # No mutable/C/int-return or enclosing renderer behavior is reconciled.
    plans = {
        "src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp": (
            "e8801713a1f53eb8a06f965e8ce624a19afa47c92a5763fb6bf359bce7f504b6",
            "const char* __cdecl GetHResultName(int);\nvoid __cdecl Object_DoNothing(const char*, const char*);\n",
            "const char* __cdecl GetHResultName(int);", (
                ("00e900c0", "PixelFormat* CubeData::CreateSurface(Texture* texture)",
                 805, "f0e4935bf3ac163c3ae244d4180ffce5e3e5bff803ee8410a0891f986e79a5e8", (("hr",1),)),
                ("00e8fe10", "PixelProxy* OwnerProxy::NiDX9RenderedTextureData_CreateSurf(TextureProxy* source, int multisample)",
                 1315, "7dda473e00ef7d4de6ee18de881de9adf9706b6f989f6fb536e6e3a1b80194be", (("hr",1),)),
            )),
        "src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer.cpp": (
            "e914f328db02f060fb74a83e0cd9c9c8572eba550df03ab4d768a022a60a5d33",
            "const char* __cdecl GetHResultName(int code);\nvoid __cdecl Object_DoNothing(const char* fmt, const char* text);\n",
            "const char* __cdecl GetHResultName(int code);", (
                ("00e6de70", "bool __thiscall FUN_00e6de70_cls::NiDX9Renderer_UnLockDynamicTexture(FUN_00e6de70_A* a1)",
                 978, "41ec67d4bedd9035a98ee4258651c9e3846d00684049f41fea83f3847db514e6", (("r",1),("r3",1),)),
                ("00e6f6e0", "bool RendX::NiDX9Renderer_FastCopy(const BufX* pkSrc, BufX* pkDest, const RectUX* pkSrcRect, unsigned int uiDestX, unsigned int uiDestY)",
                 1745, "674a95a6c0ce92541efcf031f373814feb7eb37d54afd0a12b0619281e45c0cf", (("hr",1),)),
            )),
        "src/gamebryo2.2/corelibs/niconsolerenderer/nid3dpass.cpp": (
            "d3ab11559ffc96cfa57d09e162c95776bc1181af274b0a802dac6217a7018dde",
            "const char* GetHResultName(HRESULT result);\nvoid Object_DoNothing(const char* format, ...);\n",
            "const char* GetHResultName(HRESULT result);", (
                ("00e7cf50", "bool NiDX9AdditionalDepthStencilBufferData::Recreate(IDirect3DDevice9* pkD3DDevice9)",
                 1490, "c823105a062cbf4ccb7af22a14fc3e325c52dfb9fd7560737f99e6fedfcdf8ec", (("result",1),)),
            )),
        "src/staging/blk_00e60000_o2.cpp": (
            "8649601465312ad70eef11e98293ebc84fef51a3538ac5205f1b6ac1223021fd",
            "    unsigned bytesPerPixel;\n};\nconst char* __cdecl GetHResultName(long);\nvoid __cdecl Object_DoNothing(const char*, ...);\n",
            "const char* __cdecl GetHResultName(long);", (
                ("00e68150", "void __cdecl NiDX9SourceTextureData_CopyDataToSurfaceLevel(CopyPixels* pSourcePixels, unsigned level, CopySurface* surface, unsigned face)",
                 1947, "d71ca3617ac6ae7f726b2d230798f743eb7517c0627b9a7148969918013a1c7e", (("hr",2),)),
                ("00e682b0", "bool TextureOwner::CreateTextureFromInput(TextureInput* input, int format)",
                 1094, "221a41c625e3cfa315a559414b1c42cd72aa37dafb3ec8c86e7219b03d39c27a", (("hr",1),)),
                ("00e683d0", "void __cdecl NiDX9SourceTextureData_CopyRendererDataToSurfaceLevel(TextureAccessor* source, unsigned int level, CopySurface* surface, unsigned int face)",
                 1711, "6a0f675d9ef9a4fcfa6a9cfe81bce0d19756da2e91e734306d38a83f66ad9e73", (("result",2),)),
            )),
    }
    if relative not in plans:
        return source
    whole, anchor, declaration, scopes = plans[relative]
    canonical = 'const char* __cdecl GetHResultName(unsigned int uiResult);'
    if (hashlib.sha256(source.encode('latin1')).hexdigest() != whole
            or source.count(anchor) != 1 or anchor.count(declaration + '\n') != 1):
        raise ValueError('unexpected signed HRESULT caller source/declaration: ' + relative)
    before_lines = source.count('\n')
    source = source.replace(anchor, anchor.replace(declaration + '\n',
                            declaration + ' ' + canonical + '\n', 1), 1)
    for pc, signature, length, scope_sha, arguments in scopes:
        marker = '// @fnv 0x' + pc + '\n'
        if source.count(marker) != 1 or source.count(signature + '\n') != 1:
            raise ValueError('unexpected signed HRESULT caller marker: ' + relative)
        begin = source.index(signature + '\n')
        mark = source.index(marker)
        prefix = source[mark:begin]
        expected_prefix = (marker, marker + '// src: EXE 0x' + pc + '\n')
        body = source[begin:begin + length]
        if (prefix not in expected_prefix or not body.endswith('\n}')
                or source[begin + length:begin + length + 1] != '\n'
                or hashlib.sha256(body.encode('latin1')).hexdigest() != scope_sha):
            raise ValueError('unexpected signed HRESULT caller body: ' + relative)
        updated = body
        for variable, count in arguments:
            old = 'GetHResultName(' + variable + ')'
            new = '::GetHResultName(static_cast<unsigned int>(' + variable + '))'
            if updated.count(old) != count:
                raise ValueError('unexpected signed HRESULT argument: ' + relative)
            updated = updated.replace(old, new, count)
        if updated.count('\n') != body.count('\n'):
            raise ValueError('unexpected signed HRESULT line count: ' + relative)
        source = source[:begin] + updated + source[begin + length:]
    if source.count('\n') != before_lines:
        raise ValueError('unexpected signed HRESULT source line count: ' + relative)
    return source


def port_duplicate_solver_byte_copy_owner(source, relative):
    # Recipe 2236 owns PC D921C0. Keep all other solver functions,
    # including the distinct JSchema and one-argument enum-return shapes.
    if relative != 'src/havok/physics/constraintsolver/solve/hkpsolver_od_noo2_variant.cpp':
        return source
    marker = '// @fnv 0x00d921c0\n'
    body = (marker + '// src: GUESS 0x00d921c0 (confidence: low)\n'
            'char* __cdecl Object_ComputeValue_00d921c0(char* dst, const char* src)\n'
            '{\n    *dst = *src;\n    return dst;\n}\n')
    before = 'extern "C" void __cdecl AddScalarFloat(LocalM128* out, const LocalM128* a, const LocalM128* b);\n\n'
    after = '\nusing ::_mm_sub_ss;\n// @fnv 0x00c6ccc0\n'
    if (hashlib.sha256(source.encode('latin1')).hexdigest() !=
            'b76c4aff0fede50fd87c54de044c6f549fdf96b0ee08819bd544f7d5b4fc43b1'
            or source.count(marker) != 1 or source.count(body) != 1
            or len(body) != 170 or body.count('\n') != 7
            or hashlib.sha256(body.encode('latin1')).hexdigest() !=
            '3023e8193b3585975c9a998a583e779ac9f591f8f0da7a0aa56551e5c39d9edc'
            or source.index(body) != 1074 or len(source) - 1074 - len(body) != 608
            or source[1074-len(before):1074] != before
            or not source[1074+len(body):].startswith(after)):
        raise ValueError(f'{relative}: native solver byte copy definition drift')
    return source[:1074] + '\n' * 7 + source[1074+len(body):]


def port_duplicate_monitor_height_owner(source, relative):
    # Recipe1796 owns original PC 00e0c2c0. Omit only the copied native
    # definitions after the existing exact GetSelf variant pass.
    pins = {
        'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer_ehsc_noehsc_full_variant.cpp': (
            'adc6c8c2506e01d853cfe84f137d3fe375b6f2c720e80a971f9f78e6270d8dc4', 2396, 128076,
            '\n', '\n'),
        'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer_ehsc_noehsc_variant.cpp': (
            'd9461fb7817216d9e7ba666f99be45cbfde951afbee0ff198784594f47c3f6b7', 1972, 93882,
            '', ''),
    }
    if relative not in pins:
        return source
    digest, start, tail, before_gap, after_gap = pins[relative]
    marker = '// @fnv 0x00e0c2c0\n'
    body = (marker + '// src: HAVOK_LIB 0x00e0c2c0\n'
            'int hkMonitorStreamAnalyzer_ThreadDrawInput_computePerThreadHeightToFit(int aiDividend, int aiDivisor, int c, int aiSubtrahend, int aiOffset, int aiUnused)\n'
            '{\n    return (aiDividend / aiDivisor - aiSubtrahend) / c - aiOffset;\n}\n')
    before = 'float MaxFloat(float a, float b);\n' + before_gap
    after = after_gap + ('// @fnv 0x00e0c2e0\n'
                         'unsigned int __fastcall RoundUpToNextPowerOfTwo(unsigned int uiValue);\n')
    if (hashlib.sha256(source.encode('latin1')).hexdigest() != digest
            or source.count(marker) != 1 or source.count(body) != 1
            or len(body) != 275 or body.count('\n') != 6
            or hashlib.sha256(body.encode('latin1')).hexdigest() != '6befad5ede138e0b3ede8a59228e24ce33706d5f3f79d6a205212e4c1ff58cb2'
            or source.index(body) != start or len(source) - start - len(body) != tail
            or source[start-len(before):start] != before
            or not source[start+len(body):].startswith(after)):
        raise ValueError(f'{relative}: native monitor height copied definition drift')
    return source[:start] + '\n' * 6 + source[start+len(body):]


def port_duplicate_mesh_material_address_getter(source, relative):
    # Recipe 2818 owns the original PC address getter. Omit only the
    # copied body in recipe 2820; retain the declaration and the owner's
    # unresolved plain C storage reference, distinct from typed storage.
    if relative != 'src/staging/blk_00d40000_o2_rtm_variant.cpp':
        return source
    before = ('extern "C" int hkpStorageExtendedMeshShapeMaterialClass; '
              '// src: XBOX_RETAIL_PDB 0x01268c8c '
              '(old: DAT_01268c8c/g_01268c8c/g_kHkpMeshMaterialClass)\n')
    body = ('// @fnv 0x00d4b160\n// src: GUESS 0x00d4b160 (confidence: low)\n'
            'extern "C" void* __cdecl Object_GetGlobalObjectAddress_00d4b160()\n'
            '{\n    return &hkpStorageExtendedMeshShapeMaterialClass;\n}\n')
    after = 'struct S_00d4b170\n{\n'
    if (hashlib.sha256(source.encode('latin1')).hexdigest() !=
            '88b992523f4fa1a0bf84a754e49253f7f5893b4ace015b573cd5a35dc38b2395'
            or source.count(body.splitlines(keepends=True)[0]) != 1
            or source.count(body) != 1 or body.count('\n') != 6
            or hashlib.sha256(body.encode('latin1')).hexdigest() !=
            '0bbe4bae3fd7e0aa0d411e223b25858cfc34f8f06f5985cbcaacd83229ed2073'):
        raise ValueError(f'Unexpected {relative}: duplicate mesh material getter')
    begin = source.index(body)
    end = begin + len(body)
    if not source[:begin].endswith(before) or not source[end:].startswith(after):
        raise ValueError(f'Unexpected {relative}: duplicate mesh material getter neighbors')
    return source[:begin] + '\n' * body.count('\n') + source[end:]


def port_duplicate_heightfield_wrapper_owners(source, relative):
    # Recipe 2053 owns both original wrapper addresses. Retain the
    # genuine ProcessSphereQueries provider in 2054 and the distinct
    # unresolved C staticGetPenetrations edge in the canonical owner.
    pins = {
        'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent_gs_ehsc_nogs_noehsc_variant.cpp': (
            'fbe4f49ba828e6cdf64e3f0dbae5962047c6a56ea803db8ad46b8eb9ee01d214', False),
        'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent_rtm_variant.cpp': (
            '62fa223f094c0447a64a4f6c98e09febffffb3907965d5bea8443bea85b5c000', True),
    }
    if relative not in pins:
        return source
    source_sha, has_comment = pins[relative]
    linear_decl = ('extern "C" void __cdecl hkpHeightFieldAgent_ProcessSphereQueries'
                   '(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4);\n')
    pen_decl = ('extern "C" void __cdecl hkpHeightFieldAgent_staticGetPenetrations'
                '(void* csBody, void* hfBody, void* arg2, void* arg3);\n')
    linear = ('// @fnv 0x00d32030\n// src: HAVOK_SRC 0x00d32030\n'
              'extern "C" void __stdcall hkpHeightFieldAgent_linearCast'
              '(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4)\n'
              '{\n    hkpHeightFieldAgent_ProcessSphereQueries(arg0, arg1, arg2, arg3, arg4);\n}\n')
    pen = ('// @fnv 0x00d32150\n// src: HAVOK_SRC 0x00d32150\n'
           'extern "C" void __stdcall hkpHeightFieldAgent_getPenetrations'
           '(void* arg0, void* arg1, void* arg2, void* arg3)\n'
           '{\n    hkpHeightFieldAgent_staticGetPenetrations(arg0, arg1, arg2, arg3);\n}\n')
    before = linear_decl + ('// Forwards all five arguments unchanged to FUN_00d31d30.\n'
                            if has_comment else '')
    if (hashlib.sha256(source.encode('latin1')).hexdigest() != source_sha
            or any(source.count(body.splitlines(keepends=True)[0]) != 1
                   or source.count(body) != 1 or body.count('\n') != 6
                   or hashlib.sha256(body.encode('latin1')).hexdigest() != sha
                   for body, sha in (
                       (linear, 'e2a6def4a6f603029189e5d27b5dd7f673a88b70253ac6c50106a3edb4992f07'),
                       (pen, '283901578b330eecf43b5de0b996428cff31f6b775185cd82916cfdd979a3327')))):
        raise ValueError(f'Unexpected {relative}: duplicate heightfield wrapper bodies')
    if (source.count(before + linear + pen_decl + pen + 'extern char DAT_010ce81c;\n') != 1):
        raise ValueError(f'Unexpected {relative}: duplicate heightfield wrapper neighbors')
    return source.replace(linear, '\n' * 6, 1).replace(pen, '\n' * 6, 1)


def port_duplicate_aabb_forward_owner(source, relative, arch):
    # Recipe 1866 owns the original PC 00d1d530. Suppress only the
    # three copied native no-argument wrappers after every prior pass.
    base = 'src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils'
    pins = {
        base + '_ehsc_noehsc_variant.cpp': (
            '3e879b84b06dc8ef9b3852035f69afa2f54db9702295b92712b93bf7d84465d3', 3632, 5140),
        base + '_gs_ehsc_nogs_noehsc_variant.cpp': (
            '414aaaa1198bcb5364239b5b408667db48fbc2ab3c456f47c29f92180cd65961', 3284, 12671),
        base + '_gs_nogs_variant.cpp': (
            'c0c29f195c40f46937132e8f70596f782ac847b8d50a6bb0b85f4db31ec858c8', 3079, 3752),
    }
    if relative not in pins:
        return source
    # Both actually compiled architecture projections have these exact LF
    # bytes. Refuse any other architecture or unexplained source drift.
    import hashlib
    before, start, tail = pins[relative]
    if arch not in ('x86', 'x64') or hashlib.sha256(source.encode('latin1')).hexdigest() != before:
        raise ValueError('Unexpected final native AabbTree copy source')
    marker = '// @fnv 0x00d1d530\n'
    if source.count(marker) != 1 or source.index(marker) != start:
        raise ValueError('Unexpected copied AabbTree wrapper anchor')
    body = source[start:start + 160]
    if (len(source) - start - len(body) != tail or body.count('\n') != 6
            or hashlib.sha256(body.encode('latin1')).hexdigest() !=
            'caa0c5e8762da0bf7a0b8f7cc16ecf6fbc8efec4d971bea772d9345500a21eaa'
            or source.count('extern "C" void __cdecl Object_ProcessEntries_00d1ca00();') != 1):
        raise ValueError('Unexpected copied AabbTree body or retained extern')
    return source[:start] + '\n' * 6 + source[start + 160:]


def port_source(source, relative, arch='x64'):
    source = port_hresult_scalar_callers(source, relative)
    source = port_mesh_primitive_count_callers(source, relative)
    source = port_pathbuilder_borrowed_locations(source, relative)
    source = port_renderer_release_atomic(source, relative)
    source = port_hresult_signed_const_callers(source, relative)
    source = port_duplicate_variant_getters(source, relative)
    source = port_duplicate_bone_class_address_getters(source, relative)
    source = port_duplicate_native_self_and_rpm(source, relative)
    source = port_duplicate_mesh_material_address_getter(source, relative)
    source = port_duplicate_heightfield_wrapper_owners(source, relative)
    source = port_menu_getclass_ownership(source, relative)
    source = port_pathing_location_default(source, relative)
    if relative in {'include/hkpWorldObject.h', 'include/hkpEntity.h'}:
        # Override the actual referenced-object slot; these were reconstructed
        # as unrelated stream-writer methods in the matching sources.
        member = '    virtual ~hkpWorldObject() throw();' if relative.endswith('WorldObject.h') else '    virtual ~hkpEntity() throw();'
        if member in source:
            source = source.replace(member, member + '\n    void calcContentStatistics(hkStatisticsCollector*, const hkClass*) const override;')
    if relative == 'include/AILinearTaskThread.h':
        source = source.replace('    void StartTaskThread();', '''    void StartTaskThread();
    void StopTaskThread();
    void vfn_08() override;
    void vfn_0c() override;
    void vfn_10() override;''')
    source = LAYOUT_MACRO.sub(replace_layout_macro, source)
    # These checks follow native pointer widths or compare two native views,
    # not a fixed x86 offset. Keep them active on both targets.
    if relative not in ('include/BSShaderStage.h', 'src/bsshader/shadowlightshader.cpp',
                        'include/ImageSpaceEffect.h', 'src/bsshader/imagespaceeffect.cpp',
                        'src/staging/blk_00e80000_o2.cpp',
                        'src/bsshader/shaderbuffer.cpp', 'src/bsshader/bsshader.cpp',
                        'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dpass.cpp',
                        'src/gamebryo2.2/corelibs/niconsolerenderer/niconsoleshaderdeclaration.cpp',
                        'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer_rtm_variant.cpp',
                        'src/bsshader/bsfadenode.cpp', 'src/bsshader/bsorderednode.cpp',
                        'src/bsshader/bsbatchrenderer.cpp', 'src/bsshader/bsshaderaccumulator.cpp',
                        'src/bsshader/lighting30shader_packet.h', 'src/bsshader/lighting30shader.h',
                        'src/bsshader/lighting30shader_property.h',
                        'include/BSScissorTriShape.h',
                        'include/BSRenderStateGroup.h', 'include/BSRenderStateGroupPool.h',
                        'include/BSShaderPassPool.h',
                        'src/bsshader/lighting30shader_od_variant_o2_nood_variant.cpp',
                        'src/fallout_shared/facegen/bsfacegenninode.cpp',
                        'src/bsshader/shadowscenenode.cpp',  # Win32 portal checks have an explicit _WIN64 guard.
                        'src/bsshader/bsshadermanager.cpp', 'src/bsshader/bsshaderlightingproperty.cpp',
                        'src/bsmenu/font.cpp', 'src/bsmenu/debugtext_ob1_variant.cpp',
                        'src/gamebryo2.2/corelibs/nimain/nirangeloddata.cpp',
                        'src/gamebryo2.2/corelibs/nimain/niproperty.cpp',
                        'src/bsaudio/audio_sound_map.h', 'src/bsmenu/menu_storage.h',
                        'src/bscore/bs_string_map.h', 'include/NiUIntMap.inl', 'include/NiTMapStorage.inl',
                        'src/bscore/bs_pooled_pointer_list.h',
                        'src/bscore/bs_pooled_pointer_list_base.h',
                        'src/bssystemutilities/console/bsawardssystemutility_console_decls.h',
                        'src/fallout/misc/saveload/bgssaveloadfile_types_BGSSaveLoadFile.h'):
        source = LAYOUT_STATIC_ASSERT.sub(replace_layout_check, source)
    source = LAYOUT_TYPEDEF.sub(replace_layout_check, source)
    source = LAYOUT_ENUM.sub(replace_layout_check, source)
    if relative == 'include/NiDX9RenderState.h':
        # This range includes live render-state data, not just padding.
        source = source.replace('0xE20 - sizeof(NiD3DRenderState)', '0xE20 - 8')
    else:
        source = X86_PADDING.sub(lambda m: (
            '    alignas(float) unsigned char storage[3 * sizeof(float)];'
            if re.search(r'\bstorage\b.*\bNiLight\b', m[0]) else ''
        ), source)
    source = ALLOC_SIZE.sub(replace_alloc_size, source)
    source = SIZE_TYPEDEF.sub(r'\g<1>typedef ::size_t \2;', source)
    source = CRT_DECL.sub(replace_crt_declaration, source)
    source = re.sub(r'(\b)__security_check_cookie\(\s*unsigned\s+int\b',
                    r'\1__security_check_cookie(uintptr_t', source)
    source = re.sub(r'\bunsigned\s+int(?=\s+__security_cookie\s*;)', 'uintptr_t', source)
    source = re.sub(r'(?m)(^[ \t]*extern\s+"C"\s+void\s*\*\s*(?:__cdecl\s+)?'
                    r'__RTDynamicCast\s*\([^;{}]*?\))\s*;', r'\1 throw(...);', source)
    if '__asm' in source or relative in {
        'include/TESPackage.h', 'include/Actor.h', 'src/fallout_shared/creaturesounds.cpp',
        'src/staging/blk_00ae0000_od.cpp',
    }:
        source = port_assembly(source, relative)
    source = re.sub(r'(?m)^[ \t]*extern\s+"C"\s+unsigned\s+long\s+__readfsdword\([^;]*\);', '', source)
    source = re.sub(r'\b__readfsdword\(\s*0x2[cC]\s*\)', 'FnvThreadLocalStorage()', source)
    source = re.sub(r'\[\s*SA_(?:Pre|Post)\s*\([^]]*\)\s*\]', '', source)
    source = re.sub(r'\bextern\s*"C"(?=[A-Za-z_])', 'extern "C" ', source)
    source = re.sub(r'(?m)^([ \t]*)typedef\s+int\s+ptrdiff_t\s*;', r'\1typedef ::ptrdiff_t ptrdiff_t;', source)
    source = SYSTEM_INCLUDE.sub(lambda m: '#pragma pack(push, 8)\n' + m[0] + '\n#pragma pack(pop)', source)
    source = port_namespace_allocators(source)
    source = port_startup(port_modern_dependencies(source, relative), relative)
    source = port_tasklets(source, relative)
    source = port_paths(source, relative)
    source = port_obstacles(source, relative)
    result = port_scene(port_files(port_settings(source, relative), relative), relative)
    result = port_textures(port_targets(port_objects(result, relative), relative), relative)
    result = port_sdm(port_memory(port_shaders(port_vertex_buffers(result, relative), relative), relative), relative)
    result = port_lifecycle(port_havok_memory(port_nistream(result, relative), relative), relative)
    result = port_random(port_audio(port_movies(result, relative), relative), relative)
    result = port_tiles(port_tes_cell(port_tes_files(result, relative), relative), relative)
    result = port_sky(result, relative)
    result = port_tasks(result, relative)
    result = port_ai(result, relative)
    result = port_radio(result, relative)
    result = port_controls(result, relative)
    result = port_animation(result, relative)
    result = port_loading(result, relative)
    result = port_render_cleanup(result, relative)
    result = port_grid(result, relative)
    result = port_fixed_strings(result, relative)
    result = port_crt(result, relative)
    result = port_keys(result, relative)
    result = port_game_settings(result, relative)
    result = port_game_values(result, relative)
    result = port_calendar(result, relative)
    result = port_accessors(result, relative)
    result = port_combat(result, relative)
    result = port_actions(result, relative)
    result = port_goals(result, relative)
    result = port_strategies(result, relative)
    result = port_plans(result, relative)
    result = port_loading_menu_query(result, relative)
    if arch == 'x86':
        result = port_controller_reads(result, relative)
        result = port_controller_id(result, relative)
        result = port_fall_state(result, relative)
        result = port_controller_position(result, relative)
        result = port_proxy_shape(result, relative)
        result = port_havok_object(result, relative)
        result = port_proxy_velocity(result, relative)
        result = port_havok_zero(result, relative)
        result = port_havok_identity(result, relative)
        result = port_havok_assign(result, relative)
        result = port_shape_info(result, relative)
        result = port_rigid_velocity(result, relative)
        result = port_island(result, relative)
        result = port_dict_arrays(result, relative)
        result = port_mesh_arrays(result, relative)
    # Use the tag from the defining header even when a list specialization
    # is instantiated before that header. MSVC encodes the first declaration.
    if 'class TES' in result:
        result = re.sub(r'\bclass (TESWaterForm|TESWeather|TESImageSpace);', r'struct \1;', result)
    if arch == 'x86' and 'Interlocked' in result:
        # Hand-declared WinAPI imports collide with Win32 SDK intrinsic macros.
        # Route address-taken and direct uses through the same stdcall wrappers.
        result = _ATOMIC_IMPORT.sub(lambda m: '\n' * m[0].count('\n'), result)
        result = _ATOMIC_USE.sub(r'FnvWin32\1', result)
    elif arch == 'x64' and relative == 'src/staging/blk_00de0000_o2.cpp':
        # PC 00df7a60 / 00df9840 increment a LONG before releasing a semaphore.
        # The x64 SDK expresses this scalar operation as an intrinsic, not an import.
        old_import = ('extern "C" __declspec(dllimport) long __stdcall '
                      'InterlockedExchangeAdd(volatile long* value, long increment);')
        calls = ('InterlockedExchangeAdd(static_cast<volatile long*>(m_p1c), 1);',
                 'InterlockedExchangeAdd(member18, 1);')
        if result.count('InterlockedExchangeAdd') != 3 or any(
                result.count(text) != 1 for text in (old_import, *calls)):
            raise ValueError('Expected only the two PC ExchangeAdd callers in blk_00de0000_o2.cpp')
        result = result.replace(old_import, 'extern "C" long _InterlockedExchangeAdd(volatile long*, long);\n'
                                            '#pragma intrinsic(_InterlockedExchangeAdd)')
        for call in calls:
            result = result.replace(call, '_' + call)
    result = port_duplicate_monitor_height_owner(result, relative)
    result = port_duplicate_solver_byte_copy_owner(result, relative)
    result = port_duplicate_aabb_forward_owner(result, relative, arch)
    if arch == 'x86':
        result = port_aabb_index(result, relative)
        result = port_kd_query(result, relative)
        result = port_monitor_slot(result, relative)
        result = port_triangle(result, relative)
        result = port_clamped_acos(result, relative)
        result = port_vector_checks(result, relative)
        result = port_mesh_normals(result, relative)
        result = port_quaternion_matrix(result, relative)
        result = port_axis_angle(result, relative)
        result = port_quat_normalize(result, relative)
        result = port_havok_inverse(result, relative)
        result = port_ragdoll(result, relative)
        result = port_hk_text(result, relative)
        result = port_hk_pack(result, relative)
        result = port_hk_layout(result, relative)
        result = port_relocations(result, relative)
        result = port_hk_offset(result, relative)
        result = port_hk_ptr_lookup(result, relative)
        result = port_hk_writers(result, relative)
        result = port_hk_hull_diagnostics(result, relative)
        result = port_hk_buffered(result, relative)
        result = port_array_writer(result, relative)
        result = port_hk_deep(result, relative)
        result = port_hk_platform(result, relative)
        result = port_hk_members(result, relative)
        result = port_hk_string_calls(result, relative)
        result = port_hk_tagged(result, relative)
        result = port_hk_compare(result, relative)
        result = port_hk_stats(result, relative)
        result = port_stat_size(result, relative)
        result = port_hk_reset(result, relative)
        result = port_hk_tracer(result, relative)
        result = port_free_lists(result, relative)
        result = port_large(result, relative)
        result = port_free_owner(result, relative)
        result = port_pages(result, relative)
        result = port_locks(result, relative)
        result = port_sweep(result, relative)
        result = port_hk_resources(result, relative)
        result = port_hk_attributes(result, relative)
        result = port_hk_classes(result, relative)
        result = port_win32_string_calls(result, relative)
        result = port_router_users(result, relative)
        result = port_archive(result, relative)
        result = port_world_snapshot(result, relative)
        result = port_physics_system(result, relative)
        result = port_serialized_entry(result, relative)
        result = port_contact_endian(result, relative)
        result = port_contact_pending(result, relative)
        result = port_contact_load(result, relative)
        result = port_contact_atom(result, relative)
        result = port_contact_tim(result, relative)
        result = port_contact_pair(result, relative)
        result = port_agent_track(result, relative)
        result = port_union_find(result, relative)
        result = port_island_split(result, relative)
        result = port_constraint_owner(result, relative)
        result = port_runtime_storage(result, relative)
        result = port_constraint_array(result, relative)
        result = port_constraint_info(result, relative)
        result = port_memory_fill(result, relative)
        result = port_memory_copy(result, relative)
        result = port_job_wait(result, relative)
        result = port_job_lock(result, relative)
        result = port_job_thread(result, relative)
        result = port_job_handles(result, relative)
        result = port_job_dispatch(result, relative)
        result = port_job_pool(result, relative)
        result = port_mt_system(result, relative)
        result = port_job_queries(result, relative)
        result = port_job_insert(result, relative)
        result = port_dynamics(result, relative)
        result = port_sector(result, relative)
        result = port_commands(result, relative)
        result = port_process_input(result, relative)
        result = port_toi(result, relative)
        result = port_binding(result, relative)
        result = port_process_agent(result, relative)
        result = port_transformed(result, relative)
        result = port_relative_transform(result, relative)
        result = port_interpolate(result, relative)
        result = port_child_input(result, relative)
        result = port_move(result, relative)
        result = port_feature_cache(result, relative)
        result = port_flip_input(result, relative)
        result = port_bv_tree(result, relative)
        result = port_tree_callers(result, relative)
        result = port_agent_entries(result, relative)
        result = port_child_track(result, relative)
        result = port_child_time(result, relative)
        result = port_child_filter(result, relative)
        result = port_grow_refs(result, relative)
        result = port_grow_ptrs(result, relative)
        result = port_indent(result, relative)
        result = port_summary(result, relative)
        result = port_by_type(result, relative)
        result = port_details(result, relative)
        result = port_frames(result, relative)
        result = port_scene_passes(result, relative)
        result = port_scene_bounds(result, relative)
        result = port_point_zero(result, relative)
        result = port_doors(result, relative)
        result = port_property_reads(result, relative)
        result = port_material(result, relative)
        result = port_colors(result, relative)
        result = port_light_colors(result, relative)
        result = port_scene_equal(result, relative)
        result = port_four(result, relative)
        result = port_key_equal(result, relative)
        result = port_position_curves(result, relative)
        result = port_gamebryo_moves(result, relative)
        result = port_mesh_growth(result, relative)
        result = port_splice(result, relative)
        result = port_viewer_arrays(result, relative)
        result = port_edge_reserve(result, relative)
        result = port_hull_buffers(result, relative)
        result = port_hull_geometry(result, relative)
        result = port_hull_owners(result, relative)
        result = port_hull_view(result, relative)
        result = port_centroid(result, relative)
        result = port_mass(result, relative)
        result = port_limits(result, relative)
        result = port_warning(result, relative)
        result = port_form_reads(result, relative)
        result = port_bool_settings(result, relative)
        result = port_save_debug(result, relative)
        result = port_start_cell(result, relative)
        result = port_animation_settings(result, relative)
        result = port_float_literals(result, relative)
        result = port_identities(result, relative)
        result = port_package(result, relative)
        result = port_actor_stop(result, relative)
        result = port_destination(result, relative)
        result = port_path_save(result, relative)
        result = port_actor_lock(result, relative)
        result = port_request_origin(result, relative)
        result = port_actor_cache(result, relative)
        result = port_actor_radius(result, relative)
        result = port_actor_flags(result, relative)
        result = port_actor_callbacks(result, relative)
        result = port_actor_skills(result, relative)
        result = port_npc_class(result, relative)
        result = port_form_stream(result, relative)
        result = port_stream_reads(result, relative)
        result = system_file(result, relative)
        result = ni_stricmp(result, relative)
        result = tga_rows(result, relative)
        result = dds_formats(result, relative)
        result = image_readers(result, relative)
        result = palette(result, relative)
        result = pixel_converters(result, relative)
        result = port_detection(result, relative)
        result = port_program_flow(result, relative)
        result = port_pack_reserve(result, relative)
        if relative in ('include/NiObjectNET.h', 'include/NiNode.h', 'include/NiCamera.h'):
            anchor = {'include/NiObjectNET.h': '    NiObjectNET();',
                      'include/NiNode.h': '    NiNode(unsigned short arraySize);',
                      'include/NiCamera.h': '    NiCamera();'}[relative]
            if result.count(anchor) != 1:
                raise ValueError('Missing scene constructor in ' + relative)
            result = result.replace(anchor, anchor + '\n    bool IsEqual(NiObject*) const override;')
        if relative == 'src/gamebryo2.2/corelibs/niparticle/nipsysgravityfieldmodifier_od_variant.cpp':
            # The 004A0C10 body is the void NiPoint3 method, not the
            # length-returning 00457910. Keep the existing arithmetic.
            start = result.index('extern double DAT_01017cf8;\nstruct FUN_004a0c10_s')
            end = result.index('    if (len > DAT_01017cf8)', start)
            result = (result[:start] + '// 004A0C10; 01017CF8 is a widened single, not double 1e-6.\n'
                      'void NiPoint3::Unitize()\n{\n'
                      '    const float len = static_cast<const NiPoint3&>(*this).ComputeMagnitude();\n'
                      '    if (len > static_cast<double>(1.0e-6f))' +
                      result[end + len('    if (len > DAT_01017cf8)'):])
        elif relative == 'src/fallout_shared/bgsprimitive_ob1_variant.cpp':
            # blk_00440000_od.cpp already owns 004579E0 with this exact forwarding call.
            wrapper = 'inline float NiSqrt_004579e0(float value) { return sqrt_004019b0(value); }'
            if result.count(wrapper) != 1:
                raise ValueError('Win32 primitive square root wrapper changed')
            result = result.replace(wrapper, 'float __cdecl NiSqrt_004579e0(float);')
        elif relative in ('src/gamebryo2.2/corelibs/nicollision/niobbox.cpp',
                          'src/gamebryo2.2/corelibs/nimain/nibound_h_unit.cpp',
                          'src/staging/blk_00a80000_o2.cpp'):
            # 004B4500: globalfunc.cpp owns the same row-dot-vector product.
            product = ('#define M3_ROW_DOT_V(i) m_pEntry[i][0] * kV.x + m_pEntry[i][1] * kV.y + m_pEntry[i][2] * kV.z\n'
                       'inline NiPoint3 NiMatrix3::operator*(const NiPoint3& kV) const\n{\n'
                       '    return NiPoint3(M3_ROW_DOT_V(0), M3_ROW_DOT_V(1), M3_ROW_DOT_V(2));\n}\n'
                       '#undef M3_ROW_DOT_V')
            if result.count(product) != 1:
                raise ValueError('Win32 matrix-vector inline copy changed')
            result = result.replace(product, '')
        elif relative == 'src/gamebryo2.2/corelibs/nianimation/nirollcontroller.cpp':
            # 00A485E0 inlines the same signed rows as 004A0C90 in tesnpc.cpp.
            first = result.index('#define ROLL_M3_ROW(')
            last = result.index('#undef ROLL_M3_ROW', first) + len('#undef ROLL_M3_ROW')
            if 'inline void NiMatrix3::MakeZRotation(float fAngle)' not in result[first:last]:
                raise ValueError('Win32 roll rotation copy changed')
            result = result[:first] + result[last:]
        elif relative == 'src/effectsetting.cpp':
            anchor = 'int __cdecl FUN_00ec6da0(const char*, const char*);'
            if result.count(anchor) != 1:
                raise ValueError('Win32 BSstrcmp dependency changed')
            result = result.replace(anchor, '#include "fnv_string_compare.inl"')
        elif relative == 'src/fallout_shared/tesfullname.cpp':
            begin = result.index('struct FUN_004870f0_shell : public TESFullName')
            end = result.index('// @fnv 0x00487050', begin)
            result = result[:begin] + '#include "fnv_full_name.inl"\n\n' + result[end:]
            result = result.replace('((TESFullNameSetter*)apName)->SetName((const char*)pChunkData);',
                                    'apName->SetFullName(static_cast<const char*>(pChunkData));')
            result = result.replace('((TESFullNameSetter*)apName)->SetName(0);',
                                    'apName->SetFullName(static_cast<const char*>(nullptr));')
        elif relative == 'src/fallout_shared/tesobjectrefr.cpp':
            result = result.replace('((FullNameLengthView*)name)->GetModelLength()', 'name->GetFullNameLength()')
        elif relative == 'src/fallout/interface/menus/containermenu.cpp':
            result = result.replace('!pFullName->GetLength()', '!pFullName->GetFullNameLength()')
        elif relative == 'src/fallout_shared/tesobjectcell.cpp':
            # 00555740 passes a 260-byte local to 00489100, the const setter.
            result = result.replace('((TESFullName*)((char*)this + 0x18))->SetFullName(pfullname);',
                                    '((TESFullName*)((char*)this + 0x18))->SetFullName(static_cast<const char*>(pfullname));')
        # NiStream.h defines a struct. In units that only see forward
        # declarations MSVC otherwise encodes NiStream& as AAV, not AAU.
        # Do not edit private class definitions or other stream types.
        if 'class NiStream;' in result:
            result = re.sub(r'(?m)^class NiStream;', 'struct NiStream;', result)
        if relative == 'include/NiObjectNET.h':
            anchor = '    void SaveBinary(NiStream&) override;'
            if result.count(anchor) != 1:
                raise ValueError('missing NiObjectNET stream declarations')
            result = result.replace(anchor, anchor + '\n    void PostLinkObject(NiStream&) override;')
        result = monitor_owners(result, relative)
        result = curve_owners(result, relative)
        result = vehicle_owners(result, relative)
        result = scene_owners(result, relative)
        result = world_owners(result, relative)
        result = geometry_owners(result, relative)
        result = iterator_owners(result, relative)
        result = process_owners(result, relative)
        result = collision_accessors(result, relative)
        result = vector_owner(result, relative)
        result = vector_mul(result, relative)
        result = staging_owners(result, relative)
        result = nitarray_owner(result, relative)
        result = separate_drivers(result, relative)
        result = player_owners(result, relative)
        result = variant_helpers(result, relative)
        result = vertex_counts(result, relative)
        result = skin_bones(result, relative)
        result = face_geometry(result, relative)
        result = shader_loaders(result, relative)
        result = rtti_owners(result, relative)
        result = texture_sets(result, relative)
        result = group_accessors(result, relative)
        result = native_keys(result, relative)
        result = native_refcounts(result, relative)
        result = clone_map(result, relative)
        result = task_references(result, relative)
        result = thread_interface(result, relative)
        result = task_queue(result, relative)
        result = sound_list(result, relative)
        result = obstacle_queue(result, relative)
        result = reference_queue(result, relative)
        result = task_map(result, relative)
        result = task_map_insert(result, relative)
        result = task_map_remove(result, relative)
        result = task_map_iterator(result, relative)
        result = precision_timer(result, relative)
        result = media_state(result, relative)
        result = media_access(result, relative)
        result = collision_tables(result, relative)
        result = collision_pairs(result, relative)
        result = collision_contacts(result, relative)
        result = collision_triangles(result, relative)
        result = collision_stream(result, relative)
        result = collision_distances(result, relative)
        result = system_callback(result, relative)
        result = file_cache(result, relative)
        result = warning_context(result, relative)
        result = message_owner(result, relative)
        result = loaded_references(result, relative)
        result = tree_manager(result, relative)
        result = terrain_roots(result, relative)
        result = menu_roots(result, relative)
        result = splatter(result, relative)
        result = shader_init(result, relative)
        result = radio_sync(result, relative)
        result = frame_clock(result, relative)
        result = display_passes(result, relative)
        result = gpu_caps(result, relative)
        result = lod_fade(result, relative)
        result = dimmers(result, relative)
        result = render_targets(result, relative)
        result = output_flags(result, relative)
        result = shader_options(result, relative)
        result = viewport(result, relative)
        result = shader_level(result, relative)
        result = multisample(result, relative)
        result = image_converter(result, relative)
        result = blur_settings(result, relative)
        result = motion_blur(result, relative)
        result = pause_menu(result, relative)
        result = menu_detach(result, relative)
        result = menu_lists(result, relative)
        result = menu_visibility(result, relative)
        result = interface_checks(result, relative)
        result = shader_sdm(result, relative)
        result = frame_state(result, relative)
        result = ui_queries(result, relative)
        result = search_path(result, relative)
        result = main_sdm(result, relative)
        result = startup_warnings(result, relative)
        result = nvidia_probe(result, relative)
        result = parallel_update(result, relative)
        result = menu_registry(result, relative)
        result = book_arrays(result, relative)
        result = book_instances(result, relative)
        result = book_cameras(result, relative)
        result = manager_slots(result, relative)
        result = impact_history(result, relative)
        result = nav_render(result, relative)
        result = menu_background(result, relative)
        result = canopy(result, relative)
        result = accumulator(result, relative)
        result = shader_callbacks(result, relative)
        result = shader_locks(result, relative)
        result = render_merge(result, relative)
        result = pass_tree(result, relative)
        result = pass_dispatch(result, relative)
        result = particle_loaders(result, relative)
        result = scene_basis(result, relative)
        result = camera_aim(result, relative)
        result = camera_stream(result, relative)
        result = camera_clone(result, relative)
        result = screen_camera(result, relative)
        result = screen_texture(result, relative)
        result = dither_property(result, relative)
        result = net_copy(result, relative)
        result = alpha_property(result, relative)
        result = fog_property(result, relative)
        result = stencil_property(result, relative)
        result = bs_fog(result, relative)
        result = sky_roots(result, relative)
        result = sky_settings(result, relative)
        result = world_sky(result, relative)
        result = sky_update(result, relative)
        result = precip_update(result, relative)
        result = atomic_counts(result, relative)
        result = process_phases(result, relative)
        result = actor_restore(result, relative)
        result = magic_light(result, relative)
        result = vats_state(result, relative)
        result = actor_fields(result, relative)
        result = script_runner(result, relative)
        result = projectile_list(result, relative)
        result = actor_fade(result, relative)
        result = player_reset(result, relative)
        result = audio_fade(result, relative)
        result = audio_queue(result, relative)
        result = audio_manager(result, relative)
        result = audio_thread(result, relative)
        result = audio_precache(result, relative)
        result = audio_state(result, relative)
        result = terminal_geometry(result, relative)
        result = model_release(result, relative)
        result = menu_scene(result, relative)
        result = scene_children(result, relative)
        result = shadow_queue(result, relative)
        result = shadow_dispatch(result, relative)
        result = shadow_consumers(result, relative)
        result = texture_purge(result, relative)
        result = memory_level(result, relative)
        result = face_access(result, relative)
        result = scrap_manager(result, relative)
        result = cell_eviction(result, relative)
        result = cell_process(result, relative)
        result = cell_effects(result, relative)
        result = cell_middle_low(result, relative)
        result = background_ref(result, relative)
        result = shadow_graph(result, relative)
        result = portal_lifetime(result, relative)
        result = cell_lookup(result, relative)
        result = cell_placement(result, relative)
        result = port_grid_start(result, relative)
        result = port_start_files(result, relative)
        result = port_cell_scripts(result, relative)
        result = sort_lists(result, relative)
        result = compile_lists(result, relative)
        result = default_objects(result, relative)
        result = sound_settings(result, relative)
        result = sound_lookup(result, relative)
        result = random_sound(result, relative)
        result = field_owners(result, relative)
        result = topic_setup(result, relative)
        result = bad_forms(result, relative)
        result = faction_start(result, relative)
        result = progression_start(result, relative)
        result = compile_nav(result, relative)
        result = package_start(result, relative)
        result = display_start(result, relative)
        result = wind_start(result, relative)
        result = material_start(result, relative)
        result = animation_clocks(result, relative)
        result = combat_gravity(result, relative)
        result = process_lifetime(result, relative)
        result = frame_followers(result, relative)
        result = process_receivers(result, relative)
        result = frame_fov(result, relative)
        result = particle_cache(result, relative)
        result = frame_receivers(result, relative)
        result = frame_fader(result, relative)
        result = rendered_selection(result, relative)
        result = loading_query(result, relative)
        result = save_manager(result, relative)
        result = console_visible(result, relative)
        result = script_cache(result, relative)
        result = frame_services(result, relative)
        result = menu_timers(result, relative)
        result = menu_requests(result, relative)
        result = queue_predicate(result, relative)
        result = idle_timer(result, relative)
        result = sleep_wait(result, relative)
        result = tes_tags(result, relative)
        result = rendered_transition(result, relative)
        result = reference_owner(result, relative)
        result = world_noise(result, relative)
        result = texture_image(result, relative)
        result = encounter_level(result, relative)
        result = map_space(result, relative)
        result = footsteps(result, relative)
        result = package_location(result, relative)
        result = package_doors(result, relative)
        result = face_dimensions(result, relative)
        result = actor_factions(result, relative)
        result = face_texture(result, relative)
        result = face_path(result, relative)
        result = orientation(result, relative)
        result = reference_script(result, relative)
        result = inventory_temp(result, relative)
        result = script_locals(result, relative)
        result = radio_stations(result, relative)
        result = pending_references(result, relative)
        result = radio_signals(result, relative)
        result = radio_playback(result, relative)
        result = audio_clock(result, relative)
        result = sound_handles(result, relative)
        result = audio_listener(result, relative)
        result = string_format(result, relative)
        result = hud_messages(result, relative)
        result = tile_truth(result, relative)
        result = property_updates(result, relative)
        result = ni_allocation(result, relative)
        result = bounded_copy(result, relative)
        result = radio_dialogue(result, relative)
        result = radio_receivers(result, relative)
        result = media_playback(result, relative)
        result = radio_selection(result, relative)
        result = radio_creation(result, relative)
        result = radio_activation(result, relative)
        result = radio_pipboy(result, relative)
        result = media_open(result, relative)
        result = radio_access(result, relative)
        result = power(result, relative)
        result = subtitle_options(result, relative)
        result = subtitle(result, relative)
        result = topic_result(result, relative)
        result = station_registry(result, relative)
        result = default_topics(result, relative)
        result = radio_task(result, relative)
        result = station_path(result, relative)
        result = reference_distance(result, relative)
        result = door_search(result, relative)
        result = startup_accessors(result, relative)
        result = particle_modifier(result, relative)
        result = controller_targets(result, relative)
        result = particle_pools(result, relative)
        result = particle_types(result, relative)
        result = particle_factories(result, relative)
        result = particle_cleanup(result, relative)
        result = specular_property(result, relative)
        result = vertex_color(result, relative)
        result = string_palette(result, relative)
        result = key_release(result, relative)
        result = bool_keys(result, relative)
        result = key_io(result, relative)
        result = bool_data(result, relative)
        result = legacy_animation(result, relative)
        result = anim_notes(result, relative)
        result = ik_notes(result, relative)
        result = interpolator(result, relative)
        result = key_channels(result, relative)
        result = bool_interp(result, relative)
        result = key_ranges(result, relative)
        result = float_interp(result, relative)
        result = blend_weights(result, relative)
        result = blend_loaders(result, relative)
        result = blend_point(result, relative)
        result = blend_rotation(result, relative)
        result = blend_color(result, relative)
        result = blend_transform(result, relative)
        result = blend_tread(result, relative)
        result = tread_track(result, relative)
        result = spline_data(result, relative)
        result = spline_interpolators(result, relative)
        result = color_data(result, relative)
        result = color_interpolator(result, relative)
        result = accum_math(result, relative)
        result = accum_blend(result, relative)
        result = position_io(result, relative)
        result = position_data(result, relative)
        result = position_vats(result, relative)
        result = position_interp(result, relative)
        result = rotation_io(result, relative)
        result = rotation_fill(result, relative)
        result = rotation_data(result, relative)
        result = rotation_sample(result, relative)
        result = rotation_interp(result, relative)
        result = transform_data(result, relative)
        result = transform_interp(result, relative)
        result = stream_link_reads(result, relative)
        result = controller_io(result, relative)
        result = processor_callbacks(result, relative)
        result = collision_data(result, relative)
        result = world_callbacks(result, relative)
        result = world_walk(result, relative)
        result = world_filter(result, relative)
        result = loaded_bound(result, relative)
        result = water_root(result, relative)
        result = water_settings(result, relative)
        result = water_defaults(result, relative)
        result = water_system(result, relative)
        result = water_startup(result, relative)
        result = water_display(result, relative)
        result = sequence_helper(result, relative)
        result = text_keys(result, relative)
        result = light_types(result, relative)
        result = light_lifecycle(result, relative)
        result = light_controllers(result, relative)
        result = light_color_loader(result, relative)
        result = range_node(result, relative)
        result = av_palette(result, relative)
        result = shade_property(result, relative)
        result = culling_property(result, relative)
        result = sort_adjust(result, relative)
        result = ordered_node(result, relative)
        result = value_node(result, relative)
        result = scene_clone(result, relative)
        result = bound_queries(result, relative)
        result = shadow_object_lights(result, relative)
        result = renderer_diagnostics(result, relative)
        result = image_texture(result, relative)
        result = shader_creators(result, relative)
        result = creator_map(result, relative)
        result = adapter_formats(result, relative)
        result = d3d9_loader(result, relative)
        result = d3d9_interface(result, relative)
        result = render_formats(result, relative)
        result = system_desc(result, relative)
        result = pool_locks(result, relative)
        result = particle_tasks(result, relative)
        result = screen_pool(result, relative)
        result = shader_factory(result, relative)
        result = shader_constants(result, relative)
        result = factory_maps(result, relative)
        result = shader_devices(result, relative)
        result = program_factory(result, relative)
        result = d3d_factory(result, relative)
        result = geometry_groups(result, relative)
        result = converter_classes(result, relative)
        result = texture_transforms(result, relative)
        result = look_at_loader(result, relative)
        result = main_readers(result, relative)
        result = save_maps(result, relative)
        result = form_changes(result, relative)
        result = unloaded_form(result, relative)
        result = save_initial(result, relative)
        result = reconstruct(result, relative)
        result = damage_map(result, relative)
        result = world_models(result, relative)
        result = face_node(result, relative)
        result = screen_lod(result, relative)
        result = bsp_node(result, relative)
        result = billboard_node(result, relative)
        result = skin_data(result, relative)
        result = skin_instance(result, relative)
        result = skin_partition(result, relative)
        result = material_registry(result, relative)
        result = material_library(result, relative)
        result = metrics(result, relative)
        result = dismember_skin(result, relative)
        result = ni_accumulator(result, relative)
        result = agd_stream(result, relative)
        result = agd_objects(result, relative)
        result = screen_geometry(result, relative)
        result = triangle_data(result, relative)
        result = geometry_slots(result, relative)
        result = geometry_comparison(result, relative)
        result = dynamic_triangles(result, relative)
        result = triangle_normals(result, relative)
        result = geometry_lifetime(result, relative)
        result = triangle_objects(result, relative)
        result = old_screen_data(result, relative)
        result = particle_objects(result, relative)
        result = particle_mesh_objects(result, relative)
        result = particle_system_objects(result, relative)
        result = particle_cloning(result, relative)
        result = particle_emission(result, relative)
        result = mesh_emitter(result, relative)
        result = modifier_binding(result, relative)
        result = combat_dialogue(result, relative)
        result = message_queue(result, relative)
        result = clone_process(result, relative)
        result = controller_lifetime(result, relative)
        result = controller_loaders(result, relative)
        result = controller_containers(result, relative)
        result = manager_binding(result, relative)
        result = sequence_loader(result, relative)
        result = float_slots(result, relative)
        result = alpha_loader(result, relative)
        result = material_color_loader(result, relative)
        result = extra_controllers(result, relative)
        result = instance_rendering(result, relative)
        result = geometry_dispatch(result, relative)
        result = light_manager(result, relative)
        result = shader_dispatch(result, relative)
        result = accumulator_lifetime(result, relative)
        result = transform_controller(result, relative)
        result = uv_controller(result, relative)
        result = uv_data(result, relative)
        result = particle_float(result, relative)
        result = particle_bool(result, relative)
        result = particle_position(result, relative)
        result = time_slots(result, relative)
        if relative == 'src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp':
            from x86_doors import edit as edit_pixel_loader
            result = edit_pixel_loader(result, 'void __cdecl CreateSpawnedPixelData();',
                                      'NiObject* __cdecl CreateSpawnedPixelData();')
            result = edit_pixel_loader(result, 'FUN_00a64900("NiPixelData", CreateSpawnedPixelData);',
                                      'NiStream::RegisterObjectLoader("NiPixelData", CreateSpawnedPixelData);')
        result = startup_loaders(result, relative)
        result = persistent_textures(result, relative)
        result = startup_constructors(result, relative)
        result = shader_map_names(result, relative)
        result = keyframe_manager(result, relative)
        result = shader_packing(result, relative)
        result = shader_declaration(result, relative)
        result = pass_stages(result, relative)
        result = error_shader(result, relative)
        result = presented_targets(result, relative)
        result = world_callers(result, relative)
        result = world_transform(result, relative)
        result = vertex_upload(result, relative)
        result = precache(result, relative)
        result = recreate_device(result, relative)
        result = shader_reset(result, relative)
        result = target_binding(result, relative)
        result = additional_depth(result, relative)
        result = texture_maps(result, relative)
        result = shader_controllers(result, relative)
        result = material_lifecycle(result, relative)
        result = particle_manager(result, relative)
        result = queued_model(result, relative)
        result = model_paths(result, relative)
        result = emitter_slots(result, relative)
        result = emitter_lifetime(result, relative)
        result = multi_emitter(result, relative)
        result = master_particle(result, relative)
    return result


def prepare_tree(root, destination, arch='x64'):
    """Copy sources into the build directory and apply native substitutions."""
    for directory in ('include', 'src', 'third_party'):
        for original in (root / directory).rglob('*'):
            if not original.is_file():
                continue
            relative = original.relative_to(root)
            target = destination / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            if relative.as_posix() == 'include/fnv_asm_helpers.h':
                if arch == 'x86':
                    shutil.copy2(original, target.with_name('fnv_win32_cpu_helpers.h'))
                continue
            if directory != 'third_party' and original.suffix in SOURCE_SUFFIXES:
                raw = original.read_bytes()
                # A number of units contain legacy source characters. Keep their
                # bytes and preserve the original newline style in the overlay.
                source = raw.decode('latin1').replace('\r\n', '\n')
                output = port_source(source, relative.as_posix(), arch)
                if output != source:
                    raw = output.replace('\n', '\r\n' if b'\r\n' in raw else '\n').encode('latin1')
                if not target.is_file() or target.read_bytes() != raw:
                    target.write_bytes(raw)
            elif not target.is_file() or original.stat().st_mtime != target.stat().st_mtime:
                shutil.copy2(original, target)
    for header in Path(__file__).with_name('x64').iterdir():
        if header.suffix in {'.h', '.inl'}:
            shutil.copy2(header, destination / 'include' / header.name)
    native = Path(__file__).with_name('x64')
    shutil.copy2(native / 'fnv_settings.cpp', destination / 'src/bsmain/fnv_settings.cpp')
    shutil.copy2(native / 'fnv_file_finder.inc', destination / 'include/fnv_file_finder.inc')


def refresh_selected_tree(root, destination, selected, arch='x64'):
    """Refresh selected units, their local includes, and shared headers."""
    if not (destination / 'include/fnv_x64.h').is_file():
        raise ValueError('the reusable source overlay has not been built')
    prepare_selected_tree(root, destination, selected, arch)


def prepare_selected_tree(root, destination, selected, arch='x64'):
    """Generate native headers plus the selected source closure, even for a standalone test."""
    root = root.resolve()
    selected = set(selected)
    pending = selected | {
            item.relative_to(root).as_posix() for item in (root / 'include').rglob('*') if item.is_file()
    }
    done = set()
    while pending:
        relative = pending.pop()
        if relative in done:
            continue
        done.add(relative)
        if relative == 'include/fnv_asm_helpers.h':
            if arch == 'x86':
                (destination / 'include').mkdir(parents=True, exist_ok=True)
                shutil.copy2(root / relative, destination / 'include/fnv_win32_cpu_helpers.h')
            continue
        original = root / relative
        target = destination / relative
        if original.suffix not in SOURCE_SUFFIXES:
            continue
        raw = original.read_bytes()
        source = raw.decode('latin1').replace('\r\n', '\n')
        output = port_source(source, relative, arch)
        # The overlay can add relative includes which the original matching
        # unit did not use. Refresh that dependency closure as well.
        for header in set(re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', source + '\n' + output)):
            dependency = (original.parent / header).resolve()
            if dependency.is_relative_to(root) and dependency.is_file():
                pending.add(dependency.relative_to(root).as_posix())
        if output != source:
            raw = output.replace('\n', '\r\n' if b'\r\n' in raw else '\n').encode('latin1')
        if not target.is_file() or target.read_bytes() != raw:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(raw)
    for native in Path(__file__).with_name('x64').iterdir():
        if native.suffix in {'.h', '.inl', '.inc'}:
            shutil.copy2(native, destination / 'include' / native.name)
    if 'src/bsmain/setting_h_unit.cpp' in selected:
        shutil.copy2(Path(__file__).with_name('x64') / 'fnv_settings.cpp',
                     destination / 'src/bsmain/fnv_settings.cpp')
