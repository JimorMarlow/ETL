#pragma once
/**
 * @file etl_wifi_setup_html.h
 * @brief HTML шаблон для страницы настройки WiFi
 */

#include <Arduino.h>

namespace etl
{
    namespace webui
    {
        // HTML шаблон в PROGMEM
        const char HTML_TEMPLATE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
    <title>WiFi Setup</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, 'Helvetica Neue', Arial, sans-serif; background: #FFFFFF; min-height: 100vh; color: #1C1C1E; padding: 16px; }
        .container { max-width: 480px; margin: 0 auto; }
        .header { display: flex; justify-content: space-between; align-items: center; padding-bottom: 20px; border-bottom: 1px solid #C6C6C8; margin-bottom: 20px; }
        .header-title { font-size: 17px; font-weight: 600; color: #1C1C1E; }
        body.ui-scale .header-title, body.large-font .header-title { font-size: 20px; }
        .lang-btn { padding: 6px 12px; border: none; border-radius: 10px; background: #F2F2F7; font-size: 14px; font-weight: 500; cursor: pointer; transition: all 0.2s; height: 32px; box-sizing: border-box; color: #8E8E93; }
        body.ui-scale .lang-btn, body.large-font .lang-btn { font-size: 17px; }
        .lang-btn.active { background: #007AFF; color: #FFFFFF; }
        .lang-btn:hover { background: #007AFF; color: #FFFFFF; }
        .back-btn { width:44px;height:44px;border:none;border-radius:10px;background:#F2F2F7;color:#8E8E93;cursor:pointer;display:flex;align-items:center;justify-content:center;transition:all 0.2s;font-size:20px;flex-shrink:0; }
        .back-btn:hover { background:#007AFF;color:#FFFFFF; }
        .ui-settings-container { background: #F2F2F7; border-radius: 12px; padding: 16px; margin-bottom: 20px; }
        .ui-settings-title { font-size: 15px; font-weight: 600; color: #1C1C1E; margin-bottom: 12px; }
        body.ui-scale .ui-settings-title, body.large-font .ui-settings-title { font-size: 18px; }
        .ui-setting-item { display: flex; justify-content: space-between; align-items: center; padding: 8px 0; }
        .ui-setting-label { font-size: 15px; color: #1C1C1E; }
        body.ui-scale .ui-setting-label, body.large-font .ui-setting-label { font-size: 18px; }
        .ios-toggle { position: relative; width: 51px; height: 31px; }
        .ios-toggle input { opacity: 0; width: 0; height: 0; }
        .ios-toggle-slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #E9E9EA; transition: 0.3s; border-radius: 34px; }
        .ios-toggle-slider:before { position: absolute; content: ""; height: 27px; width: 27px; left: 2px; bottom: 2px; background-color: white; transition: 0.3s; border-radius: 50%; box-shadow: 0 2px 4px rgba(0,0,0,0.2); }
        .ios-toggle input:checked + .ios-toggle-slider { background-color: #34C759; }
        .ios-toggle input:checked + .ios-toggle-slider:before { transform: translateX(20px); }
        body.ui-scale, body.large-font { font-size: 120%; }
        body.ui-scale .device-name, body.large-font .device-name { font-size: 24px; }
        body.ui-scale .device-description, body.large-font .device-description { font-size: 18px; }
        body.ui-scale .status-text, body.large-font .status-text { font-size: 18px; }
        body.ui-scale .status-details, body.large-font .status-details { font-size: 15px; }
        body.ui-scale .section-title, body.large-font .section-title { font-size: 20px; }
        body.ui-scale .network-name, body.large-font .network-name { font-size: 18px; }
        body.ui-scale .network-signal, body.large-font .network-signal { font-size: 15px; }
        body.ui-scale .network-lock, body.large-font .network-lock, body.ui-scale .network-checkmark, body.large-font .network-checkmark { font-size: 16px; }
        body.ui-scale .inline-show-password-btn, body.large-font .inline-show-password-btn { font-size: 15px; }
        body.ui-scale .ap-settings-title, body.large-font .ap-settings-title { font-size: 18px; }
        body.ui-scale .input-label, body.large-font .input-label { font-size: 15px; }
        body.ui-scale .input-field, body.large-font .input-field { height: 52px; font-size: 18px; }
        body.ui-scale .show-password-btn, body.large-font .show-password-btn { font-size: 15px; }
        body.ui-scale .btn, body.large-font .btn { height: 52px; font-size: 18px; }
        body.ui-scale .modal, body.large-font .modal { padding: 24px; }
        body.ui-scale .modal-title, body.large-font .modal-title { font-size: 20px; }
        body.ui-scale .modal-message, body.large-font .modal-message { font-size: 18px; }
        body.ui-scale .modal-btn, body.large-font .modal-btn { height: 48px; font-size: 17px; }
        body.ui-scale .ui-setting-label, body.large-font .ui-setting-label { font-size: 18px; }
        .device-info-container { background: #F2F2F7; border-radius: 12px; padding: 16px; margin-bottom: 20px; display: flex; align-items: center; gap: 16px; }
        .device-icon { width: 80px; height: 80px; flex-shrink: 0; }
        .device-icon svg { width: 100%; height: 100%; }
        .device-info-content { flex: 1; min-width: 0; padding-left: 8px; }
        .device-name { font-size: 20px; font-weight: 700; color: #1C1C1E; margin-bottom: 4px; }
        .device-description { font-size: 15px; font-weight: 400; color: #8E8E93; line-height: 1.4; }
        /* Loading overlay — показывается до загрузки конфига */
        .loading-overlay { display: flex; align-items: center; justify-content: center; gap: 12px; padding: 20px; background: #F2F2F7; border-radius: 12px; margin-bottom: 20px; color: #8E8E93; font-size: 16px; }
        .loading-overlay.hidden { display: none; }
        .loading-overlay .spinner { width: 20px; height: 20px; border: 2px solid #C7C7CC; border-top-color: #007AFF; border-radius: 50%; animation: spin 0.8s linear infinite; }
        .status-section { background: #F2F2F7; border-radius: 10px; padding: 16px; margin-bottom: 20px; display: flex; align-items: center; gap: 12px; }
        .status-indicator { width: 12px; height: 12px; border-radius: 50%; flex-shrink: 0; }
        .status-indicator.disconnected { background: #FF3B30; }
        .status-indicator.connecting { background: #FF9500; animation: pulse 1s infinite; }
        .status-indicator.connected { background: #34C759; }
        .status-indicator.error { background: #FF3B30; animation: pulse 1s infinite; }
        @keyframes pulse { 0%, 100% { opacity: 1; } 50% { opacity: 0.5; } }
        .status-text { flex: 1; font-size: 15px; color: #1C1C1E; }
        .status-details { font-size: 13px; color: #8E8E93; margin-top: 4px; }
        body.ui-scale .status-text, body.large-font .status-text { font-size: 18px; }
        body.ui-scale .status-details, body.large-font .status-details { font-size: 15px; }
        .status-text.bold-value { font-weight: 700 !important; }
        .status-details.bold-value { font-weight: 700 !important; }
        #statusText.bold-value { font-weight: 700 !important; }
        #statusDetails.bold-value { font-weight: 700 !important; }
        .refresh-btn { padding: 6px 16px; border: 1px solid #007AFF; border-radius: 8px; background: #FFFFFF; color: #007AFF; font-size: 14px; font-weight: 500; cursor: pointer; transition: all 0.2s; height: 32px; box-sizing: border-box; display: flex; align-items: center; gap: 8px; }
        .refresh-btn:hover { background: #007AFF; color: #FFFFFF; }
        .refresh-btn:disabled { opacity: 0.5; cursor: not-allowed; }
        .refresh-spinner { width: 16px; height: 16px; border: 2px solid #007AFF; border-top-color: transparent; border-radius: 50%; animation: spin 0.8s linear infinite; flex-shrink: 0; }
        .btn-spinner { width: 18px; height: 18px; border: 2px solid currentColor; border-top-color: transparent; border-radius: 50%; animation: spin 0.8s linear infinite; flex-shrink: 0; }
        .btn-with-spinner { display: flex; align-items: center; justify-content: center; gap: 8px; }
        .section-title { font-size: 17px; font-weight: 600; color: #1C1C1E; margin-bottom: 12px; display: flex; align-items: center; gap: 8px; }
        .section-title-spinner { width: 16px; height: 16px; border: 2px solid #007AFF; border-top-color: transparent; border-radius: 50%; animation: spin 0.8s linear infinite; flex-shrink: 0; }
        .networks-list { background: #F2F2F7; border-radius: 10px; overflow: hidden; margin-bottom: 20px; }
        .network-item { display: flex; align-items: center; padding: 14px 16px; border-bottom: 1px solid #C6C6C8; cursor: pointer; transition: background 0.2s; }
        .network-item:last-child { border-bottom: none; }
        .network-item.selected:last-child { border-bottom: 1px solid rgba(255, 255, 255, 0.3); }
        .network-item:hover { background: #E5E5EA; }
        .network-item.selected { background: #007AFF; }
        .network-item.selected .network-name, .network-item.selected .network-signal, .network-item.selected .network-lock { color: #FFFFFF; }
        .network-icon { margin-right: 12px; font-size: 18px; }
        .network-info { flex: 1; }
        .network-name { font-size: 15px; font-weight: 500; color: #1C1C1E; margin-bottom: 4px; }
        .network-signal { font-size: 13px; color: #8E8E93; }
        .network-lock-wrapper { display: flex; align-items: center; gap: 4px; margin-left: 8px; }
        .network-lock { font-size: 14px; color: #8E8E93; line-height: 1; }
        .network-checkmark { font-size: 14px; color: #34C759; line-height: 1; }
        .inline-password-section { background: #FFFFFF; padding: 12px 16px; border-left: 1px solid #007AFF; border-right: 1px solid #007AFF; border-bottom: 1px solid #007AFF; border-bottom-left-radius: 10px; border-bottom-right-radius: 10px; animation: slideDown 0.3s ease-out; overflow: hidden; }
        @keyframes slideDown { from { opacity: 0; transform: translateY(-10px); } to { opacity: 1; transform: translateY(0); } }
        .inline-password-row { display: flex; gap: 8px; align-items: center; }
        .inline-password-input-wrapper { flex: 1; position: relative; display: flex; align-items: center; }
        .inline-password-input { width: 100%; height: 40px; padding: 0 12px; padding-right: 60px; border: 1px solid #C6C6C8; border-radius: 8px; font-size: 15px; color: #1C1C1E; background: #FFFFFF; transition: border-color 0.2s; }
        .inline-password-input:focus { outline: none; border-color: #007AFF; }
        .inline-password-input::placeholder { color: #C7C7CC; }
        .inline-show-password-btn { position: absolute; right: 8px; top: 50%; transform: translateY(-50%); padding: 4px 10px; border: none; background: transparent; color: #007AFF; font-size: 13px; font-weight: 500; cursor: pointer; height: 32px; display: flex; align-items: center; justify-content: center; }
        .inline-join-btn { height: 40px; padding: 0 20px; border: none; border-radius: 8px; background: #007AFF; color: #FFFFFF; font-size: 15px; font-weight: 600; cursor: pointer; transition: all 0.2s; white-space: nowrap; display: flex; align-items: center; justify-content: center; }
        .inline-join-btn:hover { background: #0056CC; }
        .inline-join-btn:disabled { opacity: 0.7; cursor: not-allowed; }
        .inline-join-btn.connecting { opacity: 1; cursor: wait; }
        .inline-disconnect-btn { width: 100%; height: 40px; border: none; border-radius: 8px; background: #FF3B30; color: #FFFFFF; font-size: 15px; font-weight: 600; cursor: pointer; transition: all 0.2s; }
        .inline-disconnect-btn:hover { background: #D63026; }
        .inline-disconnect-btn:disabled { opacity: 0.5; cursor: not-allowed; }
        .inline-error { background: #FF3B30; border-radius: 8px; padding: 8px 12px; margin-bottom: 8px; display: flex; align-items: center; justify-content: space-between; gap: 12px; overflow: hidden; }
        .inline-error-text { flex: 1; font-size: 13px; color: #FFFFFF; font-weight: 500; }
        .inline-retry-btn { padding: 4px 12px; border: 1px solid #FFFFFF; border-radius: 6px; background: transparent; color: #FFFFFF; font-size: 12px; font-weight: 600; cursor: pointer; transition: all 0.2s; white-space: nowrap; }
        .inline-retry-btn:hover { background: rgba(255, 255, 255, 0.2); }
        .ap-settings-section { background: #F2F2F7; border-radius: 10px; padding: 16px; margin-bottom: 20px; }
        .ap-settings-title { font-size: 15px; font-weight: 600; color: #1C1C1E; margin-bottom: 12px; padding-bottom: 8px; border-bottom: 1px solid #C6C6C8; }
        .input-group { margin-bottom: 12px; }
        .input-group:last-child { margin-bottom: 0; }
        .input-label { display: block; font-size: 13px; font-weight: 500; color: #8E8E93; margin-bottom: 6px; }
        .input-wrapper { position: relative; display: flex; align-items: center; }
        .input-field { width: 100%; height: 44px; padding: 0 12px; border: 1px solid #C6C6C8; border-radius: 8px; font-size: 15px; color: #1C1C1E; background: #FFFFFF; transition: border-color 0.2s; }
        .input-field:focus { outline: none; border-color: #007AFF; }
        .input-field::placeholder { color: #C7C7CC; }
        .show-password-btn { position: absolute; right: 12px; padding: 6px 10px; border: none; background: transparent; color: #007AFF; font-size: 13px; font-weight: 500; cursor: pointer; }
        body.ui-scale .show-password-btn { font-size: 15px; }
        .btn { width: 100%; height: 44px; border: none; border-radius: 10px; font-size: 15px; font-weight: 600; cursor: pointer; transition: all 0.2s; margin-bottom: 12px; }
        body.ui-scale .btn { height: 52px; font-size: 18px; }
        .btn:last-child { margin-bottom: 0; }
        .btn-primary { background: #007AFF; color: #FFFFFF; }
        .btn-primary:hover { background: #0056CC; }
        .btn-primary:disabled { opacity: 0.5; cursor: not-allowed; }
        .btn-secondary { background: #FFFFFF; color: #007AFF; border: 1px solid #007AFF; }
        .btn-secondary:hover { background: #007AFF; color: #FFFFFF; }
        .btn-danger { background: #FF3B30; color: #FFFFFF; }
        .btn-danger:hover { background: #D63026; }
        .spinner { display: inline-block; width: 16px; height: 16px; border: 2px solid #1C1C1E; border-top-color: transparent; border-radius: 50%; animation: spin 0.8s linear infinite; }
        @keyframes spin { to { transform: rotate(360deg); } }
        .modal-overlay { position: fixed; top: 0; left: 0; right: 0; bottom: 0; background: rgba(0, 0, 0, 0.5); display: none; justify-content: center; align-items: center; z-index: 1000; }
        .modal-overlay.active { display: flex; }
        .modal { background: #FFFFFF; border-radius: 14px; padding: 20px; max-width: 320px; width: 90%; }
        body.ui-scale .modal { padding: 24px; }
        .modal-title { font-size: 17px; font-weight: 600; color: #1C1C1E; margin-bottom: 12px; }
        body.ui-scale .modal-title { font-size: 20px; }
        .modal-message { font-size: 15px; color: #1C1C1E; margin-bottom: 20px; line-height: 1.4; }
        body.ui-scale .modal-message { font-size: 18px; }
        .modal-buttons { display: flex; gap: 12px; }
        .modal-btn { flex: 1; height: 40px; border: none; border-radius: 8px; font-size: 15px; font-weight: 600; cursor: pointer; }
        body.ui-scale .modal-btn { height: 48px; font-size: 17px; }
        .modal-btn-cancel { background: #F2F2F7; color: #1C1C1E; }
        .modal-btn-confirm { background: #FF3B30; color: #FFFFFF; }
        .hidden { display: none !important; }

        /* Dark Theme Styles */
        body.dark-theme { background: #1C1C1E; color: #FFFFFF; }
        body.dark-theme .header { border-bottom-color: #38383A; }
        body.dark-theme .header-title { color: #FFFFFF; }
        body.dark-theme .lang-btn { background: #3A3A3C; color: #98989D; }
        body.dark-theme .lang-btn:hover { background: #007AFF; color: #FFFFFF; }
        body.dark-theme .lang-btn.active { background: #007AFF; color: #FFFFFF; }
        body.dark-theme .back-btn { background: #3A3A3C; color: #98989D; }
        body.dark-theme .back-btn:hover { background: #007AFF; color: #FFFFFF; }
        body.dark-theme .ui-settings-container { background: #2C2C2E; }
        body.dark-theme .ui-settings-title { color: #FFFFFF; }
        body.dark-theme .ui-setting-label { color: #FFFFFF; }
        body.dark-theme .device-info-container { background: #2C2C2E; }
        body.dark-theme .device-name { color: #FFFFFF; }
        body.dark-theme .device-description { color: #98989D; }
        body.dark-theme .loading-overlay { background: #2C2C2E; color: #98989D; }
        body.dark-theme .loading-overlay .spinner { border-color: #3A3A3C; border-top-color: #007AFF; }
        body.dark-theme .status-section { background: #2C2C2E; }
        body.dark-theme .status-text { color: #FFFFFF; }
        body.dark-theme .status-details { color: #98989D; }
        body.dark-theme .section-title { color: #FFFFFF; }
        body.dark-theme .networks-list { background: #2C2C2E; }
        body.dark-theme .network-item { border-bottom-color: #38383A; }
        body.dark-theme .network-item:hover { background: #3A3A3C; }
        body.dark-theme .network-name { color: #FFFFFF; }
        body.dark-theme .network-signal { color: #98989D; }
        body.dark-theme .network-lock { color: #98989D; }
        body.dark-theme .network-checkmark { color: #30D158; }
        body.dark-theme .inline-password-section { background: #2C2C2E; border-left-color: #007AFF; border-right-color: #007AFF; border-bottom-color: #007AFF; }
        body.dark-theme .inline-password-input { background: #1C1C1E; border-color: #38383A; color: #FFFFFF; }
        body.dark-theme .inline-password-input:focus { border-color: #007AFF; }
        body.dark-theme .inline-password-input::placeholder { color: #636366; }
        body.dark-theme .inline-show-password-btn { color: #0A84FF; }
        body.dark-theme .inline-join-btn { background: #007AFF; color: #FFFFFF; }
        body.dark-theme .inline-join-btn:hover { background: #0056CC; }
        body.dark-theme .inline-disconnect-btn { background: #FF453A; color: #FFFFFF; }
        body.dark-theme .inline-disconnect-btn:hover { background: #D63026; }
        body.dark-theme .ap-settings-section { background: #2C2C2E; }
        body.dark-theme .ap-settings-title { color: #FFFFFF; border-bottom-color: #38383A; }
        body.dark-theme .input-label { color: #98989D; }
        body.dark-theme .input-field { background: #1C1C1E; border-color: #38383A; color: #FFFFFF; }
        body.dark-theme .input-field:focus { border-color: #007AFF; }
        body.dark-theme .input-field::placeholder { color: #636366; }
        body.dark-theme .show-password-btn { color: #0A84FF; }
        body.dark-theme .btn-secondary { background: #1C1C1E; color: #0A84FF; border-color: #0A84FF; }
        body.dark-theme .btn-secondary:hover { background: #0A84FF; color: #FFFFFF; }
        body.dark-theme .refresh-btn { background: #1C1C1E; border-color: #0A84FF; color: #0A84FF; }
        body.dark-theme .refresh-btn:hover { background: #0A84FF; color: #FFFFFF; }
        body.dark-theme .refresh-spinner { border-color: #0A84FF; border-top-color: transparent; }
        body.dark-theme .spinner { border-color: #FFFFFF; border-top-color: transparent; }
        body.dark-theme .modal { background: #2C2C2E; }
        body.dark-theme .modal-title { color: #FFFFFF; }
        body.dark-theme .modal-message { color: #FFFFFF; }
        body.dark-theme .modal-btn-cancel { background: #3A3A3C; color: #FFFFFF; }
        body.dark-theme .modal-btn-confirm { background: #FF453A; color: #FFFFFF; }

        @media (max-width: 480px) { body { padding: 12px; } .device-info-container { padding: 12px; } .device-icon { width: 60px; height: 60px; } .device-info-content { padding-left: 4px; } .device-name { font-size: 18px; } .device-description { font-size: 14px; } }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <div style="display:flex;align-items:center;gap:8px">
                <button class="back-btn" id="backBtn" title="Back">&#x2190;</button>
                <div class="header-title" data-i18n="title">Settings</div>
            </div>
            <button class="lang-btn" id="langToggleBtn" title="Toggle language">RU</button>
        </div>
        <!-- Loading overlay — показывается до загрузки конфига -->
        <div class="loading-overlay" id="loadingOverlay">
            <span class="spinner"></span>
            <span data-i18n="loading_settings">Loading settings...</span>
        </div>
        <div class="device-info-container hidden" id="deviceInfoContainer">
            <div class="device-icon" id="deviceIcon"></div>
            <div class="device-info-content">
                <div class="device-name" id="deviceName">DEVICE_NAME_PLACEHOLDER</div>
                <div class="device-description" id="deviceDescription">DEVICE_DESC_PLACEHOLDER</div>
            </div>
        </div>
        <div class="ui-settings-container hidden" id="uiSettingsContainer">
            <div class="ui-settings-title" data-i18n="ui_settings_title">Interface Settings</div>
            <div class="ui-setting-item">
                <span class="ui-setting-label" data-i18n="dark_theme_label">Dark Theme</span>
                <label class="ios-toggle">
                    <input type="checkbox" id="darkThemeToggle">
                    <span class="ios-toggle-slider"></span>
                </label>
            </div>
            <div class="ui-setting-item">
                <span class="ui-setting-label" data-i18n="large_font_label">Large Font</span>
                <label class="ios-toggle">
                    <input type="checkbox" id="largeFontToggle">
                    <span class="ios-toggle-slider"></span>
                </label>
            </div>
            <div class="ui-setting-item">
                <span class="ui-setting-label" data-i18n="bold_values_label">Bold Values</span>
                <label class="ios-toggle">
                    <input type="checkbox" id="boldValuesToggle">
                    <span class="ios-toggle-slider"></span>
                </label>
            </div>
        </div>
        <div class="section-title" id="mainTitle">
            <span data-i18n="main_title">WiFi Setup</span>
        </div>
        <div class="status-section">
            <div class="status-indicator disconnected" id="statusIndicator"></div>
            <div class="status-text">
                <div id="statusText" data-i18n="status_disconnected">Disconnected</div>
                <div class="status-details" id="statusDetails"></div>
            </div>
            <button class="refresh-btn" id="refreshBtn" data-i18n="refresh_btn">
                <span class="refresh-btn-text">Refresh</span>
                <span class="refresh-spinner hidden" id="refreshSpinner"></span>
            </button>
        </div>
        <div class="section-title" id="sectionTitle">
            <span data-i18n="select_network">Select Network</span>
            <span class="section-title-spinner hidden" id="sectionTitleSpinner"></span>
        </div>
        <div class="networks-list" id="networksList">
            <div class="network-item" style="justify-content: center; color: #8E8E93;">
                <span data-i18n="scan_networks">Scan networks to see available networks</span>
            </div>
        </div>
        <div class="ap-settings-section">
            <div class="ap-settings-title" data-i18n="ap_settings_title">Access Point Settings</div>
            <div class="input-group">
                <label class="input-label" data-i18n="ap_ssid_label">AP SSID</label>
                <input type="text" class="input-field" id="apSsidInput" value="ESP_Device_AP">
            </div>
            <div class="input-group">
                <label class="input-label" data-i18n="ap_password_label">AP Password</label>
                <div class="input-wrapper">
                    <input type="password" class="input-field" id="apPasswordInput" value="password123">
                    <button type="button" class="show-password-btn" id="showApPasswordBtn" data-i18n="show_password">Show</button>
                </div>
            </div>
            <button class="btn btn-secondary" id="applyApSettingsBtn" style="margin-top: 12px;" data-i18n="apply_ap_settings_btn">Apply AP Settings</button>
        </div>
        <button class="btn btn-primary" id="saveRebootBtn" data-i18n="save_reboot_btn">Save & Reboot</button>
        <button class="btn btn-danger" id="factoryResetBtn" data-i18n="factory_reset_btn">Factory Reset</button>
    </div>
    <div class="modal-overlay" id="modalOverlay">
        <div class="modal">
            <div class="modal-title" id="modalTitle">Confirm</div>
            <div class="modal-message" id="modalMessage">Are you sure?</div>
            <div class="modal-buttons">
                <button class="modal-btn modal-btn-cancel" id="modalCancelBtn" data-i18n="cancel">Cancel</button>
                <button class="modal-btn modal-btn-confirm" id="modalConfirmBtn" data-i18n="confirm">Confirm</button>
            </div>
        </div>
    </div>
    <script>
        const translations = {
            en: { title: 'Settings', main_title: 'WiFi Setup', ui_settings_title: 'Interface Settings', dark_theme_label: 'Dark Theme', large_font_label: 'Large Font', bold_values_label: 'Bold Values', refresh_btn: 'Refresh', select_network: 'Select Network', scan_networks: 'Scan networks to see available networks', selected_network: 'Selected Network', password_label: 'Password', password_placeholder: 'Enter password', show_password: 'Show', hide_password: 'Hide', join_btn: 'Join', disconnect_btn: 'Disconnect', connect_btn: 'Connect', connecting: 'Connecting...', ap_settings_title: 'Access Point Settings', ap_ssid_label: 'AP SSID', ap_password_label: 'AP Password', apply_ap_settings_btn: 'Apply AP Settings', back_btn: 'Back', save_reboot_btn: 'Save & Reboot', factory_reset_btn: 'Factory Reset', status_disconnected: 'Disconnected', status_connecting: 'Connecting...', status_connected: 'Connected', status_error: 'Connection Error', confirm_reset: 'Are you sure you want to reset to factory settings?', cancel: 'Cancel', confirm: 'Confirm', success_saved: 'Settings saved! Rebooting...', success_ap_applied: 'AP settings applied! Reconnecting...', error_connection: 'Connection failed. Check password.', error_no_network: 'Please select a network first.', error_timeout: 'Connection timeout. Try again.', no_networks: 'No networks found', signal_excellent: 'Excellent', signal_good: 'Good', signal_weak: 'Weak', signal_very_weak: 'Very Weak', retry_btn: 'Retry', connection_failed: 'Connection failed. Check password.', saving: 'Saving...', resetting: 'Resetting...', rebooting: 'Rebooting...', inline_password_placeholder: 'Enter password', inline_join_btn: 'Join', inline_disconnect_btn: 'Disconnect', loading_settings: 'Loading settings...' },
            ru: { title: 'Настройки', main_title: 'Настройки WiFi', ui_settings_title: 'Настройки интерфейса', dark_theme_label: 'Тёмная тема', large_font_label: 'Увеличенный шрифт', bold_values_label: 'Ключевые значения (Bold)', refresh_btn: 'Обновить', select_network: 'Выберите сеть', scan_networks: 'Нажмите "Обновить" для поиска сетей', selected_network: 'Выбранная сеть', password_label: 'Пароль', password_placeholder: 'Введите пароль', show_password: 'Show', hide_password: 'Hide', join_btn: 'Join', disconnect_btn: 'Disconnect', connect_btn: 'Подключиться', connecting: 'Подключение...', ap_settings_title: 'Настройки точки доступа', ap_ssid_label: 'SSID точки доступа', ap_password_label: 'Пароль точки доступа', apply_ap_settings_btn: 'Применить настройки AP', back_btn: 'Назад', save_reboot_btn: 'Запомнить и перезапустить', factory_reset_btn: 'Сброс настроек', status_disconnected: 'Не подключено', status_connecting: 'Подключение...', status_connected: 'Подключено', status_error: 'Ошибка подключения', confirm_reset: 'Вы уверены, что хотите сбросить настройки к заводским?', cancel: 'Отмена', confirm: 'Подтвердить', success_saved: 'Настройки сохранены! Перезагрузка...', success_ap_applied: 'Настройки AP применены! Переподключение...', error_connection: 'Ошибка подключения. Проверьте пароль.', error_no_network: 'Пожалуйста, выберите сеть.', error_timeout: 'Превышено время подключения. Попробуйте снова.', no_networks: 'Сети не найдены', signal_excellent: 'Отличный', signal_good: 'Хороший', signal_weak: 'Слабый', signal_very_weak: 'Очень слабый', retry_btn: 'Повторить', connection_failed: 'Ошибка подключения. Проверьте пароль.', saving: 'Сохранение...', resetting: 'Сброс...', rebooting: 'Перезагрузка...', inline_password_placeholder: 'Введите пароль', inline_join_btn: 'Подключить', inline_disconnect_btn: 'Отключить', loading_settings: 'Загрузка настроек...' }
        };
        const DEFAULT_DEVICE_ICON = `<svg xmlns="http://www.w3.org/2000/svg" width="512pt" height="512pt" viewBox="0 0 512 512"><path fill="transparent" stroke="transparent" stroke-width=".25" d="M0 0h512v512H0z"/><path fill="#1d436d" stroke="#1d436d" stroke-width=".25" d="M400.39 15.33c1.97-1.22 4.39-.79 6.59-.92 5.97.16 12.03-.45 17.9.9 6 1.34 12.06 2.62 17.81 4.87 11.87 4.48 22.16 12.22 31.74 20.38 7.56 7.66 14.22 16.41 18.69 26.25 3.11 7.53 5.44 15.37 7.03 23.36.74 2.99-1.46 6.12-4.17 7.22-2.69.23-5.91.78-7.99-1.38-1.99-2.28-1.97-5.53-2.64-8.34-4.61-21.64-19.85-40.25-39.23-50.56-8.36-4.59-17.7-6.92-27.07-8.24-6.43-.7-12.95.13-19.35-.81-4.54-2.58-4.23-10.78.69-12.73ZM234.49 33.47c4.89-4.27 10.85-7.87 17.5-8.12 5.4-.21 11.04-.43 16.11 1.75 7.42 2.94 12.79 9.06 18.95 13.88 26.2 21.08 52.47 42.09 78.35 63.58 12.61 10.39 25.62 20.31 38.02 30.95 27.11 21.17 53.23 43.56 80.19 64.91 3.34 2.97 7.24 5.32 10.25 8.65 2.4 2.61 1.99 6.89-.44 9.33-6.59 7.16-12.08 15.22-18.37 22.63-4.62 5.41-8.21 11.74-13.64 16.42-3.01 2.68-7.79 2.69-10.81.02-9.37-7.45-18.09-15.75-27.98-22.54-.03 78.37 0 156.74-.06 235.11-.02 7.45-2.89 15.01-8.34 20.19-5.44 5.68-13.47 8.28-21.19 8.3-91.36-.04-182.71.01-274.06-.02-8.62-.17-17.46-3.67-22.93-10.53-4.52-5.2-6.48-12.17-6.46-18.97-.04-78.06.12-156.13-.11-234.19-6.86 4.97-13.2 10.59-19.82 15.87-3.24 2.56-6.08 5.67-9.67 7.78-3.27.34-7.39 1.13-9.92-1.53-2.6-2.41-4.58-5.39-6.67-8.23-6.23-8.42-13-16.43-19.49-24.65-2.38-3.06-5.39-5.7-7.14-9.2-.95-2.87.78-5.49 2.93-7.23 26.74-21.62 53.47-43.25 80.36-64.69 3.45-2.94 7.32-5.48 10.22-8.99.38-24.61-.03-49.25.1-73.86-.06-2.26 1.74-4.09 3.51-5.23 5.2-1.63 10.77-1.16 16.12-.71 10.27.32 20.57-.19 30.84.2 2.98-.06 4.42 2.95 4.4 5.56.34 10.12-.16 20.26.26 30.38 10.08-7.83 19.5-16.47 29.64-24.23 13-11 26.42-21.5 39.35-32.59Z"/><path fill="#fff" stroke="#fff" stroke-width=".25" d="M237.28 49.41c4.71-3.55 8.9-8.25 14.76-9.86 5.01-.55 10.9-1.23 14.81 2.68 29.46 23.84 58.96 47.64 88.23 71.71 25.47 20.53 50.93 41.09 76.19 61.87 15.5 13.12 31.67 25.41 47.36 38.29-3.02 4.41-6.98 8.04-10.22 12.26-4.32 5.05-7.83 10.88-13.05 15.1-1.41.81-2.56-.48-3.63-1.22-15.61-13.11-31.74-25.57-47.37-38.66-29.9-23.66-59.15-48.11-88.8-72.08-18.24-14.36-36.05-29.26-53.93-44.06-2.78-2.83-7.45-2.79-10.16.13-31.93 26.73-64.57 52.62-96.76 79.03-14.87 11.49-29.08 23.78-43.99 35.2-15.57 12.74-31.56 24.97-46.78 38.13-2.08 1.85-4.45 3.33-6.9 4.62C49.33 233 41 223.91 33.86 213.92c17.11-13.61 34.06-27.42 51.24-40.93 8.89-7.43 17.78-14.85 26.88-22.01 14.91-12.07 29.52-24.5 44.54-36.43 14.31-11.32 28.44-22.86 42.71-34.22 12.89-10.06 25.22-20.79 38.05-30.92Z"/><path fill="#1d436d" stroke="#1d436d" stroke-width=".25" d="M404.48 52.66c2.59-1.49 5.67-1.09 8.52-.96 4.56.62 9.23.9 13.61 2.41 16.52 5.81 30.27 19.45 35.38 36.31.95 3.52 2.56 7.6.38 10.98-1.68 3.06-5.6 3.64-8.71 2.86-4.98-2.56-4.24-8.92-6.19-13.41-4.54-10.45-13.35-19.01-23.98-23.17-6.11-1.98-12.65-1.69-18.97-2.33-5.95-1.37-5.72-11.05-.04-12.69Z"/><path fill="#a2d6fd" stroke="#a2d6fd" stroke-width=".25" d="M123.51 67.48c9.94-.11 19.89-.16 29.84-.01-.02 8.85 0 17.71.04 26.56-.12 2.12.21 4.49-1.07 6.35-1.42 1.6-3.22 2.78-4.89 4.09-7.77 5.75-14.93 12.29-22.97 17.69-.55-2.35-.94-4.73-.9-7.14.04-15.85-.1-31.69-.05-47.54Z"/><path fill="#1d436d" stroke="#1d436d" stroke-width=".25" d="M406.28 85.09c11.58-3.45 25.64 6.33 24.45 18.88.84 6.67-2.43 13.1-7.76 16.99-4.74 4.28-11.6 4.33-17.55 3.31-12.19-3.33-17.64-19.51-11.27-30.05 2.92-4.23 7.12-7.74 12.13-9.13Z"/><path fill="#fff" stroke="#fff" stroke-width=".25" d="M407.51 99.39c4.24-3.22 11.11 1.27 10.09 6.42-.41 3.01-3.71 5.07-6.61 4.85-3.87.32-7.93-4.53-5.86-8.2.54-1.2 1.39-2.23 2.38-3.07Z"/><path fill="#a2d6fd" stroke="#a2d6fd" stroke-width=".25" d="M256.35 100.26c1.18-.12 2.13.72 3.02 1.36 19.78 16.93 40.4 32.84 60.31 49.63 10.54 8.11 20.77 16.63 31.05 25.08C367.34 189.33 383.4 203 400 216c2.84 2.28 5.85 4.42 8.3 7.15.82 3.88.25 7.91.38 11.85-.03 78.68-.05 157.37.08 236.05-.76 8.04-8.6 14.72-16.67 14.38-90.72-.02-181.44-.06-272.16.02-9.09.31-17.12-8.36-16.41-17.38-.08-78.02-.1-156.04-.06-234.07.08-3.48-.28-7.01.33-10.45 1.58-2.02 3.77-3.43 5.73-5.06 33-26.31 65.7-53.02 98.64-79.4 13.5-11.54 27.64-22.29 41.2-33.76 2.22-1.81 4.37-3.82 6.99-5.07Z"/><path fill="#1d436d" stroke="#1d436d" stroke-width=".25" d="M215.46 222.71c2.88-.7 5.38 1.57 6.79 3.84 1.29 7.61-.5 15.46 1.13 23.05 8.67-.24 17.35.04 26.03-.16.1-6.82-.15-13.64.06-20.46-.08-5.43 7.68-8.89 11.53-4.99 2.03 1.68 2.32 4.48 2.37 6.94.07 6.2-.07 12.41.02 18.61 8.65-.06 17.29-.16 25.94 0 .28-6.81-.16-13.62.2-20.42.43-4.83 6.52-7.33 10.54-5.1 2.25 1.54 3.29 4.27 3.29 6.93.16 6.19-.04 12.4.05 18.6 8.22-.04 16.44-.12 24.66-.11 3.61-.14 7.66 2.73 7.45 6.62.28 9.22-.1 18.44.2 27.66 7.69.25 15.48-.67 23.1.58 6.28.99 6.75 11.37.79 13.14-3.11 1.01-6.42.87-9.61.53-4.77-.56-9.52.27-14.28.38-.1 8.42-.07 16.84-.02 25.26 7.06.25 14.12-.08 21.18.19 4.85.23 8.03 6.01 6.02 10.34-1.03 2.68-4.21 3.61-6.84 3.55-6.75.12-13.51-.12-20.26.04-.03 8.87-.07 16.84-.02 25.26 7.06.25 14.12-.08 21.18.19 4.85.23 8.03 6.01 6.02 10.34-1.03 2.68-4.21 3.61-6.84 3.55-6.75.12-13.51-.12-20.26.04-.64 8.39.02 16.81-.41 25.21-.1 3.66-4.09 5.74-7.37 5.71-8.23.17-16.47.09-24.69-.04-.12 6.86.07 13.74-.13 20.6.01 3.15-1.46 6.22-4.24 7.8-4.13 2.45-9.63-1.25-9.53-5.86-.26-7.52.16-15.05-.16-22.57-8.65.14-17.31.1-25.95-.01-.08 6.87.13 13.74-.1 20.6-.02 3.16-1.38 6.36-4.2 7.98-4.11 2.18-9.68-1.4-9.6-6-.22-7.5.08-15 0-22.5-8.94 0-17.87-.13-26.8.02-.12 7.49.13 14.99-.11 22.49.1 2.92-2.3 5.49-4.9 6.43-4.96 1.23-8.95-3.85-8.92-8.42-.17-6.79-.03-13.59.04-20.38-8.57-.22-17.15.1-25.73-.13-3.5.18-6.37-3.05-6.36-6.44-.25-7.96-.03-15.94 0-23.9-7.21-.97-14.48-.21-21.71-.52-2.46.07-4.8-1.41-6.04-3.49-1.18-3.39-.15-8.18 3.48-9.57 8.11-.64 16.27.02 24.4-.36l-.12-26.47c-7.54-.32-15.09.11-22.62-.26-2.58-.03-4.36-2.45-5.31-4.6-.76-4.28 2.58-9.35 7.22-9.17 6.88-.16 13.76 0 20.65-.12.13-8.46.08-16.91.07-25.37-6.91-.15-13.82.09-20.72-.07-4.07-.04-8.35-3.91-7.52-8.17.16-3.76 3.98-6.32 7.53-6.28 6.87-.16 13.75.06 20.62-.09.19-9.19-.15-18.39.03-27.57-.07-3.77 3.56-6.94 7.26-6.6 8.2-.07 16.41.04 24.61.03.07-6.53-.22-13.07.09-19.6.06-3.73 3.49-6.37 6.85-7.2Z"/><path fill="#fff" stroke="#fff" stroke-width=".25" d="M191.35 263.55c43.63.03 87.25-.06 130.88.09.2 38.78.01 77.57.07 116.36-.04 4.88.3 9.8-.61 14.62-43.52.06-87.03.04-130.55.03-.66-4.86-.37-9.77-.41-14.65-.04-36.34.01-72.68.01-109.02-.01-2.5.31-4.96.61-7.43Z"/><path fill="#1d436d" stroke="#1d436d" stroke-width=".25" d="M248.38 294.58c8.02-.45 16.67-1.24 23.9 3.03 7.47 4.44 14.12 11.25 16.5 19.81 2.48 7.73 2.87 16.44-.24 24.05-4.19 11.79-15.43 20.53-27.72 22.4-6.88 1.46-13.82-.82-20.02-3.66-9.23-4.29-15.48-13.31-18.27-22.89-2.38-8.7-.61-18.1 3.48-26.01 4.78-8.3 12.98-14.64 22.37-16.73Z"/><path fill="#a2d6fd" stroke="#a2d6fd" stroke-width=".25" d="M249.5 308.88c6.63-2.53 14.53-.95 19.68 3.92 2.88 2.77 5.93 5.82 6.84 9.85 1.3 6.92 1.05 14.93-4.11 20.31-6.37 7.68-18.38 8.78-26.62 3.57-9.9-5.46-12.98-19.69-6.73-28.96 2.8-3.76 6.44-7.15 10.94-8.69Z"/></svg>`;
        let currentLang = localStorage.getItem('wifiSetupLang') || 'en';
        let selectedNetwork = null;
        let networks = [];
        let isConnected = false;
        let connectionError = false;
        let emptyScanRetryCount = 0;
        const MAX_EMPTY_SCAN_RETRIES = 5;
        const INITIAL_SCAN_DELAY = 2000;
        const EMPTY_SCAN_RETRY_DELAY = 1500;
        window.deviceConfig = { version: '', description: '', iconSvg: null };
        const loadingOverlay = document.getElementById('loadingOverlay');
        const deviceInfoContainer = document.getElementById('deviceInfoContainer');
        const deviceName = document.getElementById('deviceName');
        const deviceDescription = document.getElementById('deviceDescription');
        const deviceIcon = document.getElementById('deviceIcon');
        const statusIndicator = document.getElementById('statusIndicator');
        const statusText = document.getElementById('statusText');
        const statusDetails = document.getElementById('statusDetails');
        const refreshBtn = document.getElementById('refreshBtn');
        const refreshSpinner = document.getElementById('refreshSpinner');
        const refreshBtnText = refreshBtn.querySelector('.refresh-btn-text');
        const networksList = document.getElementById('networksList');
        const langToggleBtn = document.getElementById('langToggleBtn');
        const darkThemeToggle = document.getElementById('darkThemeToggle');
        const largeFontToggle = document.getElementById('largeFontToggle');
        const boldValuesToggle = document.getElementById('boldValuesToggle');
        const uiSettingsContainer = document.getElementById('uiSettingsContainer');
        const apSsidInput = document.getElementById('apSsidInput');
        const apPasswordInput = document.getElementById('apPasswordInput');
        const showApPasswordBtn = document.getElementById('showApPasswordBtn');
        const applyApSettingsBtn = document.getElementById('applyApSettingsBtn');
        const backBtn = document.getElementById('backBtn');
        const saveRebootBtn = document.getElementById('saveRebootBtn');
        const factoryResetBtn = document.getElementById('factoryResetBtn');
        const modalOverlay = document.getElementById('modalOverlay');
        const modalTitle = document.getElementById('modalTitle');
        const modalMessage = document.getElementById('modalMessage');
        const modalCancelBtn = document.getElementById('modalCancelBtn');
        const modalConfirmBtn = document.getElementById('modalConfirmBtn');
        const sectionTitleSpinner = document.getElementById('sectionTitleSpinner');
        async function init() {
            setLanguage(currentLang);
            updateStatusUI();
            applyDeviceConfig();  // Первая попытка — контейнеры ещё скрыты
            try {
                await loadDeviceConfig();
                applyDeviceConfig();  // Заполняем данные, показываем контейнеры
                applyUISettings();
            } catch (error) { console.error('[WiFiSetup] Failed to load device config:', error); }

            // Проверка статуса подключения при загрузке страницы
            await checkConnectionStatus();

            setTimeout(() => { scanNetworks(); }, INITIAL_SCAN_DELAY);
        }
        async function checkConnectionStatus() {
            try {
                const response = await fetch('/api/status');
                const status = await response.json();
                if (status.connected) {
                    isConnected = true;
                    setStatus('connected', `${status.ssid} • ${status.ip}`);
                    // Найти сеть в списке и отметить как подключенную
                    const networkIndex = networks.findIndex(n => n.ssid === status.ssid);
                    if (networkIndex >= 0) {
                        networks[networkIndex].connected = true;
                        selectedNetwork = networkIndex;
                    }
                }
            } catch (error) {
                console.log('[WiFiSetup] Status check failed (may be in AP mode):', error.message);
            }
        }
        async function loadDeviceConfig() {
            try {
                const response = await fetch('/api/config');
                const config = await response.json();
                window.deviceConfig = {
                    version: config.device_name || 'ESP Device',
                    description: config.device_description || '',
                    iconSvg: config.device_icon_svg || null,
                    hostname: config.hostname || 'espdevice',
                    apSsid: config.ap_ssid || 'ESP_Device_AP',
                    apPassword: config.ap_password || '',
                    dark_theme: config.dark_theme || false,
                    large_font: config.large_font || false,
                    use_bold_values: config.use_bold_values || false,
                    ui_config_initialized: config.ui_config_initialized || false
                };
            } catch (error) { console.error('Failed to load device config:', error); }
        }
        function applyDeviceConfig() {
            const config = window.deviceConfig || {};
            if (config.version) deviceName.textContent = config.version;
            if (config.description) deviceDescription.textContent = config.description;
            if (config.iconSvg && config.iconSvg.trim()) { deviceIcon.innerHTML = config.iconSvg; } else { deviceIcon.innerHTML = DEFAULT_DEVICE_ICON; }
            if (config.apSsid) apSsidInput.value = config.apSsid;
            if (config.apPassword) apPasswordInput.value = config.apPassword;
            // Если config загружен — скрываем loading overlay, показываем контейнеры
            if (config.version) {
                loadingOverlay.classList.add('hidden');
                deviceInfoContainer.classList.remove('hidden');
                uiSettingsContainer.classList.remove('hidden');
            }
        }
        function applyUISettings() {
            // Проверка флага инициализации настроек интерфейса
            // Если настройки не были инициализированы, скрываем контейнер и выходим
            if (window.deviceConfig && window.deviceConfig.ui_config_initialized === false) {
                // Скрыть контейнер настроек интерфейса
                if (uiSettingsContainer) {
                    uiSettingsContainer.classList.add('hidden');
                }
                uiSettingsInitialized = false;
                return;
            }
            
            if (window.deviceConfig) {
                const config = window.deviceConfig;
                if (config.dark_theme !== undefined) darkThemeToggle.checked = config.dark_theme;
                if (config.large_font !== undefined) largeFontToggle.checked = config.large_font;
                if (config.use_bold_values !== undefined) boldValuesToggle.checked = config.use_bold_values;
            }
            // Применение классов
            if (darkThemeToggle && darkThemeToggle.checked) {
                document.body.classList.add('dark-theme');
            } else {
                document.body.classList.remove('dark-theme');
            }
            if (largeFontToggle && largeFontToggle.checked) {
                document.body.classList.add('large-font');
            } else {
                document.body.classList.remove('large-font');
            }
            // Применение bold к ключевым значениям
            const statusText = document.getElementById('statusText');
            const statusDetails = document.getElementById('statusDetails');
            console.log('[WiFiSetup] statusText:', statusText, 'statusDetails:', statusDetails);
            console.log('[WiFiSetup] boldValuesToggle.checked:', boldValuesToggle.checked);
            if (boldValuesToggle && boldValuesToggle.checked) {
                if (statusText) {
                    statusText.classList.add('bold-value');
                    console.log('[WiFiSetup] bold-value added to statusText, classList:', statusText.classList);
                }
                if (statusDetails) {
                    statusDetails.classList.add('bold-value');
                    console.log('[WiFiSetup] bold-value added to statusDetails, classList:', statusDetails.classList);
                }
            } else {
                if (statusText) {
                    statusText.classList.remove('bold-value');
                    console.log('[WiFiSetup] bold-value removed from statusText');
                }
                if (statusDetails) {
                    statusDetails.classList.remove('bold-value');
                    console.log('[WiFiSetup] bold-value removed from statusDetails');
                }
            }
            // Установка флага инициализации после применения настроек
            uiSettingsInitialized = true;
        }
        function saveUISettings() {
            fetch('/api/ui_settings', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({
                    language: currentLang,
                    dark_theme: darkThemeToggle.checked,
                    large_font: largeFontToggle.checked,
                    use_bold_values: boldValuesToggle.checked
                })
            }).catch(error => console.error('[WiFiSetup] Failed to save UI settings:', error));
        }
        // Флаг для предотвращения сохранения настроек при инициализации
        let uiSettingsInitialized = false;
        function saveAndRebootWithUI() {
            // Сохраняем настройки интерфейса перед перезагрузкой
            // Только если настройки были инициализированы
            if (uiSettingsInitialized) {
                saveUISettings();
                // Небольшая задержка для отправки настроек и прокрутки
                setTimeout(() => {
                    saveAndReboot();
                }, 500);
            } else {
                // Если настройки ещё не инициализированы, просто сохраняем и перезагружаем
                saveAndReboot();
            }
            // Прокрутка к кнопке для отображения спиннера
            saveRebootBtn.scrollIntoView({ behavior: 'smooth', block: 'center' });
        }
        function setLanguage(lang) {
            currentLang = lang;
            localStorage.setItem('wifiSetupLang', lang);
            document.querySelectorAll('[data-i18n]').forEach(el => { const key = el.getAttribute('data-i18n'); if (translations[lang][key]) el.textContent = translations[lang][key]; });
            document.querySelectorAll('[data-i18n-placeholder]').forEach(el => { const key = el.getAttribute('data-i18n-placeholder'); if (translations[lang][key]) el.placeholder = translations[lang][key]; });
            // Device info is loaded from API, not from translations
            applyDeviceConfig();
            // Обновление текста на кнопке переключения языка - показываем следующий язык
            const languages = ['en', 'ru'];
            const currentIndex = languages.indexOf(lang);
            let nextLang = 'en';
            if (currentIndex >= 0 && currentIndex < languages.length - 1) {
                nextLang = languages[currentIndex + 1];
            }
            if (langToggleBtn) langToggleBtn.textContent = nextLang.toUpperCase();
            // Сохранение языка будет выполнено только при нажатии "Save & Reboot"
            if (connectionError) showConnectionError();
            if (selectedNetwork !== null) renderNetworks();
            if (selectedNetwork !== null) {
                const passwordInput = document.getElementById(`inlinePassword_${selectedNetwork}`);
                if (passwordInput) {
                    const wrapper = passwordInput.parentElement;
                    const btn = wrapper.querySelector('.inline-show-password-btn');
                    if (btn) btn.textContent = passwordInput.type === 'text' ? translations[currentLang].hide_password : translations[currentLang].show_password;
                }
            }
        }
        function updateStatusUI() { statusIndicator.className = 'status-indicator disconnected'; statusText.textContent = translations[currentLang].status_disconnected; statusDetails.textContent = ''; if (boldValuesToggle && boldValuesToggle.checked) { statusText.classList.add('bold-value'); statusDetails.classList.add('bold-value'); } else { statusText.classList.remove('bold-value'); statusDetails.classList.remove('bold-value'); } }
        function setStatus(status, details = '') { statusIndicator.className = `status-indicator ${status}`; statusText.textContent = translations[currentLang][`status_${status}`] || status; statusDetails.textContent = details; if (boldValuesToggle && boldValuesToggle.checked) { statusText.classList.add('bold-value'); statusDetails.classList.add('bold-value'); } else { statusText.classList.remove('bold-value'); statusDetails.classList.remove('bold-value'); } }
        async function scanNetworks() {
            refreshBtn.disabled = true;
            refreshSpinner.classList.remove('hidden');
            sectionTitleSpinner.classList.remove('hidden');
            networksList.innerHTML = '<div class="network-item" style="justify-content: center;"><span class="spinner"></span></div>';
            try {
                const response = await fetch('/api/scan');
                const data = await response.json();
                networks = data.networks || [];
                renderNetworks();
                if (networks.length === 0 && emptyScanRetryCount < MAX_EMPTY_SCAN_RETRIES) {
                    emptyScanRetryCount++;
                    console.log(`[WiFiSetup] Empty scan result, retry ${emptyScanRetryCount}/${MAX_EMPTY_SCAN_RETRIES}`);
                    await new Promise(resolve => setTimeout(resolve, EMPTY_SCAN_RETRY_DELAY));
                    await scanNetworks();
                    return;
                }
            } catch (error) {
                networksList.innerHTML = `<div class="network-item" style="justify-content: center; color: #FF3B30;">Error: ${error.message}</div>`;
            }
            refreshBtn.disabled = false;
            refreshSpinner.classList.add('hidden');
            sectionTitleSpinner.classList.add('hidden');
            emptyScanRetryCount = 0;
        }
        function renderNetworks() {
            if (networks.length === 0) { networksList.innerHTML = `<div class="network-item" style="justify-content: center; color: #8E8E93;">${translations[currentLang].no_networks}</div>`; return; }
            networksList.innerHTML = networks.map((network, index) => {
                const signalStrength = getSignalStrength(network.rssi);
                const signalText = translations[currentLang][`signal_${signalStrength}`] || signalStrength;
                const lockIcon = network.encryption === 'none' ? '🔓' : '🔒';
                const checkmark = network.connected ? '✅' : '';
                const isSelected = selectedNetwork === index;
                return `
                    <div class="network-item ${isSelected ? 'selected' : ''}" data-index="${index}">
                        <span class="network-icon">📶</span>
                        <div class="network-info">
                            <div class="network-name">${escapeHtml(network.ssid)}</div>
                            <div class="network-signal">${signalText} • ${network.encryption === 'none' ? 'Open' : network.encryption}</div>
                        </div>
                        <div class="network-lock-wrapper">
                            ${checkmark ? `<span class="network-checkmark">${checkmark}</span>` : ''}
                            <span class="network-lock">${lockIcon}</span>
                        </div>
                    </div>
                    ${isSelected && !network.connected ? `
                        <div class="inline-password-section" data-index="${index}">
                            <div class="inline-error hidden" id="inlineError_${index}">
                                <span class="inline-error-text">${translations[currentLang].connection_failed}</span>
                                <button class="inline-retry-btn" onclick="retryInlineConnection(${index})">${translations[currentLang].retry_btn}</button>
                            </div>
                            <div class="inline-password-row">
                                <div class="inline-password-input-wrapper">
                                    <input type="password" class="inline-password-input" id="inlinePassword_${index}" placeholder="${translations[currentLang].inline_password_placeholder}" value="">
                                    <button type="button" class="inline-show-password-btn" onclick="toggleInlinePassword(${index})">${translations[currentLang].show_password}</button>
                                </div>
                                <button class="inline-join-btn" onclick="inlineJoinNetwork(${index})">${translations[currentLang].inline_join_btn}</button>
                            </div>
                        </div>
                    ` : ''}
                    ${isSelected && network.connected ? `
                        <div class="inline-password-section" data-index="${index}">
                            <button class="inline-disconnect-btn" onclick="inlineDisconnectNetwork(${index})">${translations[currentLang].inline_disconnect_btn}</button>
                        </div>
                    ` : ''}
                `;
            }).join('');
            networksList.querySelectorAll('.network-item').forEach(item => { item.addEventListener('click', () => selectNetwork(parseInt(item.dataset.index))); });
        }
        function getSignalStrength(rssi) { if (rssi >= -50) return 'excellent'; if (rssi >= -60) return 'good'; if (rssi >= -70) return 'weak'; return 'very_weak'; }
        function selectNetwork(index) {
            // Не сбрасываем connected у предыдущей сети — сохраняем состояние
            selectedNetwork = index;
            renderNetworks();
        }
        function inlineJoinNetwork(index) {
            const passwordInput = document.getElementById(`inlinePassword_${index}`);
            const password = passwordInput.value;
            if (password.length < 8) { alert('Password must be at least 8 characters'); return; }
            connectToNetwork(index);
        }
        function retryInlineConnection(index) {
            const errorEl = document.getElementById(`inlineError_${index}`);
            if (errorEl) errorEl.classList.add('hidden');
            inlineJoinNetwork(index);
        }
        function inlineDisconnectNetwork(index) {
            if (selectedNetwork === null) return;
            const network = networks[selectedNetwork];

            // Вызов API отключения
            fetch('/api/disconnect', { method: 'POST' })
                .then(response => response.json())
                .then(data => {
                    if (data.success) {
                        network.connected = false;
                        isConnected = false;
                        setStatus('disconnected');
                        renderNetworks();
                    } else {
                        alert('Error: ' + data.message);
                    }
                })
                .catch(error => {
                    console.error('[WiFiSetup] Disconnect error:', error);
                    alert('Disconnect failed: ' + error.message);
                });
        }
        function showConnectionError() {
            if (selectedNetwork !== null) {
                const errorEl = document.getElementById(`inlineError_${selectedNetwork}`);
                if (errorEl) errorEl.classList.remove('hidden');
            }
            connectionError = true;
        }
        function hideConnectionError() {
            if (selectedNetwork !== null) {
                const errorEl = document.getElementById(`inlineError_${selectedNetwork}`);
                if (errorEl) errorEl.classList.add('hidden');
            }
            connectionError = false;
        }
        // Опрос /api/status, пока сервер доделывает подключение (ответ "pending")
        async function waitForConnection(timeoutMs) {
            const deadline = Date.now() + timeoutMs;
            while (Date.now() < deadline) {
                await new Promise(resolve => setTimeout(resolve, 1000));
                try {
                    const response = await fetch('/api/status');
                    const status = await response.json();
                    if (status.connected) return status;
                } catch (e) {
                    // HTTP-сервер мог перезапуститься — это не повод сдаваться
                }
            }
            return null;
        }
        async function connectToNetwork(index) {
            if (selectedNetwork === null) { alert(translations[currentLang].error_no_network); return; }
            const network = networks[selectedNetwork];
            const passwordInput = document.getElementById(`inlinePassword_${selectedNetwork}`);
            const password = passwordInput ? passwordInput.value : '';
            if (password.length < 8) { alert('Password must be at least 8 characters'); return; }
            // Ищем кнопку Join через querySelector, так как nextElementSibling может указывать на кнопку Show
            const joinBtn = document.querySelector('.inline-join-btn');
            const originalBtnText = joinBtn ? joinBtn.textContent : 'Join';

            // Блокировка UI и показ спиннера
            if (joinBtn) {
                joinBtn.disabled = true;
                joinBtn.innerHTML = '<span class="spinner"></span>';
                joinBtn.classList.add('btn-with-spinner', 'connecting');
            }
            if (passwordInput) passwordInput.disabled = true;
            setStatus('connecting');
            hideConnectionError();

            try {
                // Таймаут 40 секунд: сервер сам ждёт подключения до 30 секунд
                const controller = new AbortController();
                const timeoutId = setTimeout(() => controller.abort(), 40000);

                console.log('[WiFiSetup] Starting fetch to /api/connect...');

                const response = await fetch('/api/connect', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ ssid: network.ssid, password }),
                    signal: controller.signal
                });
                clearTimeout(timeoutId);

                console.log('[WiFiSetup] Response received:', response.status);

                const data = await response.json();
                if (data.pending) {
                    // Сервер выполняет подключение в фоне: дожидаемся опросом /api/status
                    const status = await waitForConnection(30000);
                    if (status) {
                        network.connected = true;
                        isConnected = true;
                        setStatus('connected', `${network.ssid} • ${status.ip}`);
                        await new Promise(resolve => setTimeout(resolve, 500));
                        renderNetworks();
                        return;
                    }
                }
                if (data.success && !data.pending) {
                    // Успешное подключение
                    network.connected = true;
                    isConnected = true;
                    setStatus('connected', `${network.ssid} • ${data.ip}`);

                    // Небольшая задержка, чтобы пользователь увидел спиннер
                    await new Promise(resolve => setTimeout(resolve, 500));

                    // Перерисовка покажет кнопку Disconnect вместо Join
                    renderNetworks();
                } else {
                    // Ошибка подключения от сервера
                    connectionError = true;
                    showConnectionError();
                    setStatus('error', translations[currentLang].error_connection);
                    // Восстановление UI
                    if (joinBtn) {
                        joinBtn.disabled = false;
                        joinBtn.textContent = originalBtnText;
                        joinBtn.classList.remove('btn-with-spinner', 'connecting');
                    }
                    if (passwordInput) {
                        passwordInput.disabled = false;
                        passwordInput.focus();
                    }
                }
            } catch (error) {
                // Таймаут или обрыв соединения (ESP перезапускает HTTP сервер)
                if (error.name === 'AbortError' || error.message.includes('Failed to fetch')) {
                    console.log('[WiFiSetup] Connection may have succeeded, checking status...');
                    // Ждем 2 секунды и проверяем статус подключения
                    await new Promise(resolve => setTimeout(resolve, 2000));
                    try {
                        const statusResponse = await fetch('/api/status');
                        const status = await statusResponse.json();
                        if (status.connected) {
                            // Подключение успешно, несмотря на ошибку fetch
                            network.connected = true;
                            isConnected = true;
                            setStatus('connected', `${network.ssid} • ${status.ip}`);

                            // Небольшая задержка, чтобы пользователь увидел спиннер
                            await new Promise(resolve => setTimeout(resolve, 500));

                            renderNetworks();
                            return;
                        }
                    } catch (e) {
                        console.error('[WiFiSetup] Status check failed:', e);
                    }
                }
                // Ошибка подключения
                connectionError = true;
                showConnectionError();
                setStatus('error', translations[currentLang].error_timeout);
                // Восстановление UI
                if (joinBtn) {
                    joinBtn.disabled = false;
                    joinBtn.textContent = originalBtnText;
                    joinBtn.classList.remove('btn-with-spinner', 'connecting');
                }
                if (passwordInput) {
                    passwordInput.disabled = false;
                    passwordInput.focus();
                }
            }
        }
        function togglePassword(input, btn) { const isPassword = input.type === 'password'; input.type = isPassword ? 'text' : 'password'; btn.textContent = isPassword ? translations[currentLang].hide_password : translations[currentLang].show_password; }
        function toggleInlinePassword(index) {
            const passwordInput = document.getElementById(`inlinePassword_${index}`);
            const wrapper = passwordInput.parentElement;
            const showBtn = wrapper.querySelector('.inline-show-password-btn');
            if (passwordInput.type === 'password') {
                passwordInput.type = 'text';
                showBtn.textContent = translations[currentLang].hide_password;
            } else {
                passwordInput.type = 'password';
                showBtn.textContent = translations[currentLang].show_password;
            }
        }
        async function saveAndReboot() {
            saveRebootBtn.disabled = true;
            const originalText = saveRebootBtn.textContent;
            saveRebootBtn.innerHTML = '<span class="btn-spinner"></span><span>' + translations[currentLang].saving + '</span>';
            saveRebootBtn.classList.add('btn-with-spinner');
            saveRebootBtn.scrollIntoView({ behavior: 'smooth', block: 'center' });
            // Показываем оверлей загрузки
            const o=document.createElement('div');o.style.cssText='position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,0.5);display:flex;align-items:center;justify-content:center;z-index:1000';const d=document.createElement('div');d.style.cssText='background:#fff;border-radius:12px;padding:24px;max-width:280px;text-align:center';const s=document.createElement('div');s.style.cssText='width:36px;height:36px;border:3px solid #E5E5EA;border-top-color:#007AFF;border-radius:50%;animation:spin .8s linear infinite;margin:0 auto 16px';const t=document.createElement('p');t.style.cssText='margin:0;font-size:16px;color:#1C1C1E';t.textContent=currentLang==='ru'?'Загрузка контента...':'Loading content...';const k=document.createElement('style');k.textContent='@keyframes spin{to{transform:rotate(360deg)}}';d.appendChild(s);d.appendChild(t);o.appendChild(k);o.appendChild(d);document.body.appendChild(o);
            try {
                await fetch('/api/save', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ssid: networks[selectedNetwork]?.ssid, password: document.getElementById(`inlinePassword_${selectedNetwork}`)?.value || '' }) });
                // Обновление через 10 секунд — контроллер перезагружается
                setTimeout(()=>{window.location.reload()},10000);
            } catch (error) {
                if(document.body&&document.body.contains(o))document.body.removeChild(o);
                saveRebootBtn.disabled = false;
                saveRebootBtn.textContent = originalText;
                saveRebootBtn.classList.remove('btn-with-spinner');
                alert('Error: ' + error.message);
            }
        }
        function factoryReset() {
            factoryResetBtn.disabled = true;
            const originalText = factoryResetBtn.textContent;
            factoryResetBtn.innerHTML = '<span class="btn-spinner"></span><span>' + translations[currentLang].resetting + '</span>';
            factoryResetBtn.classList.add('btn-with-spinner');
            factoryResetBtn.scrollIntoView({ behavior: 'smooth', block: 'center' });
            // Показываем оверлей загрузки
            const o=document.createElement('div');o.style.cssText='position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,0.5);display:flex;align-items:center;justify-content:center;z-index:1000';const d=document.createElement('div');d.style.cssText='background:#fff;border-radius:12px;padding:24px;max-width:280px;text-align:center';const s=document.createElement('div');s.style.cssText='width:36px;height:36px;border:3px solid #E5E5EA;border-top-color:#FF3B30;border-radius:50%;animation:spin .8s linear infinite;margin:0 auto 16px';const t=document.createElement('p');t.style.cssText='margin:0;font-size:16px;color:#1C1C1E';t.textContent=currentLang==='ru'?'Загрузка контента...':'Loading content...';const k=document.createElement('style');k.textContent='@keyframes spin{to{transform:rotate(360deg)}}';d.appendChild(s);d.appendChild(t);o.appendChild(k);o.appendChild(d);document.body.appendChild(o);
            fetch('/api/reset', { method: 'POST' }).catch(()=>{});
            // Обновление через 10 секунд — контроллер перезагружается
            setTimeout(()=>{window.location.reload()},10000);
        }
        async function applyApSettings() {
            const apSsid = apSsidInput.value;
            const apPassword = apPasswordInput.value;
            if (apSsid.length === 0) { alert('AP SSID is required'); return; }
            if (apPassword.length > 0 && apPassword.length < 8) { alert('AP password must be at least 8 characters'); return; }
            try {
                const response = await fetch('/api/ap_settings', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ap_ssid: apSsid, ap_password: apPassword }) });
                const data = await response.json();
                if (data.success) showModal(translations[currentLang].success_ap_applied, () => {});
                else alert('Error: ' + data.message);
            } catch (error) { alert('Error: ' + error.message); }
        }

        function goBack() {
            console.log('[WiFiSetup] Going back to content server...');
            const o=document.createElement('div');o.style.cssText='position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,0.5);display:flex;align-items:center;justify-content:center;z-index:1000';const d=document.createElement('div');d.style.cssText='background:#fff;border-radius:12px;padding:24px;max-width:280px;text-align:center';const s=document.createElement('div');s.style.cssText='width:36px;height:36px;border:3px solid #E5E5EA;border-top-color:#007AFF;border-radius:50%;animation:spin .8s linear infinite;margin:0 auto 16px';const t=document.createElement('p');t.style.cssText='margin:0;font-size:16px;color:#1C1C1E';t.textContent=currentLang==='ru'?'Загрузка контента...':'Loading content...';const k=document.createElement('style');k.textContent='@keyframes spin{to{transform:rotate(360deg)}}';d.appendChild(s);d.appendChild(t);o.appendChild(k);o.appendChild(d);document.body.appendChild(o);
            fetch('/api/back', { method: 'POST', headers: { 'Content-Type': 'application/json' } }).catch(()=>{});
            // Обновление через 10 секунд — контроллер перезагружается (ESP8266) или переключается сервер
            setTimeout(()=>{window.location.reload()},10000);
        }

        function showModal(message, onConfirm) { modalMessage.textContent = message; modalOverlay.classList.add('active'); modalConfirmBtn.onclick = () => { modalOverlay.classList.remove('active'); onConfirm(); }; modalCancelBtn.onclick = () => { modalOverlay.classList.remove('active'); }; }
        function escapeHtml(text) { const div = document.createElement('div'); div.textContent = text; return div.innerHTML; }
        refreshBtn.addEventListener('click', scanNetworks);
        langToggleBtn.addEventListener('click', () => {
            // Переключение языка по кругу
            const languages = ['en', 'ru'];
            const currentIndex = languages.indexOf(currentLang);
            let nextLang = 'en';
            if (currentIndex >= 0 && currentIndex < languages.length - 1) {
                nextLang = languages[currentIndex + 1];
            }
            setLanguage(nextLang);
        });
        darkThemeToggle.addEventListener('change', function() {
            if (!uiSettingsInitialized) return;
            // Применяем класс сразу при переключении
            if (this.checked) {
                document.body.classList.add('dark-theme');
            } else {
                document.body.classList.remove('dark-theme');
            }
        });
        largeFontToggle.addEventListener('change', function() {
            if (!uiSettingsInitialized) return;
            // Применяем класс, но не сохраняем на сервер
            if (this.checked) {
                document.body.classList.add('large-font');
            } else {
                document.body.classList.remove('large-font');
            }
        });
        boldValuesToggle.addEventListener('change', function() {
            if (!uiSettingsInitialized) return;
            // Применяем bold к ключевым значениям
            const statusText = document.getElementById('statusText');
            const statusDetails = document.getElementById('statusDetails');
            if (this.checked) {
                if (statusText) statusText.classList.add('bold-value');
                if (statusDetails) statusDetails.classList.add('bold-value');
            } else {
                if (statusText) statusText.classList.remove('bold-value');
                if (statusDetails) statusDetails.classList.remove('bold-value');
            }
            // Не сохраняем на сервер
        });
        showApPasswordBtn.addEventListener('click', () => togglePassword(apPasswordInput, showApPasswordBtn));
        backBtn.addEventListener('click', goBack);
        saveRebootBtn.addEventListener('click', saveAndRebootWithUI);
        factoryResetBtn.addEventListener('click', factoryReset);
        applyApSettingsBtn.addEventListener('click', applyApSettings);
        init();
    </script>
</body>
</html>
)rawliteral";

    } // namespace webui
} // namespace etl
