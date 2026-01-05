import React, { useState } from 'react';
import { MdSettings, MdNotifications, MdThermostat, MdBolt, MdMic } from 'react-icons/md';

const Step6Settings = ({ houseName, address }) => {
    const [tempUnit, setTempUnit] = useState('C');
    const [notifications, setNotifications] = useState(true);
    const [energySaver, setEnergySaver] = useState(true);
    const [voiceControl, setVoiceControl] = useState(false);

    return (
        <div style={{width: '100%', display: 'flex', flexDirection: 'column', alignItems: 'center'}}>
             { }
             <div style={styles.infoCard}>
                <div style={styles.iconBox}><MdSettings size={30} color="#fff"/></div>
                <div style={{flex: 1}}>
                    <div style={{fontSize: '18px', fontWeight: '700', color: '#111C44'}}>Space Preferences</div>
                    <div style={{fontSize: '14px', color: '#A3AED0'}}>Customize how your smart home works</div>
                </div>
            </div>

            { }
            <div style={{width: '100%', maxWidth: '600px', marginTop: '30px', padding: '0 20px'}}>
                
                { }
                <div style={styles.settingRow}>
                    <div style={styles.settingLabel}>
                        <div style={styles.iconCircle}><MdThermostat color="#2B6FF4"/></div>
                        <div>
                            <div style={styles.labelTitle}>Temperature Unit</div>
                            <div style={styles.labelDesc}>Choose your preferred unit</div>
                        </div>
                    </div>
                    <div style={styles.toggleGroup}>
                        <div 
                            style={tempUnit === 'C' ? styles.toggleOptionActive : styles.toggleOption}
                            onClick={() => setTempUnit('C')}
                        >°C</div>
                        <div 
                            style={tempUnit === 'F' ? styles.toggleOptionActive : styles.toggleOption}
                            onClick={() => setTempUnit('F')}
                        >°F</div>
                    </div>
                </div>

                { }
                <div style={styles.settingRow}>
                    <div style={styles.settingLabel}>
                        <div style={styles.iconCircle}><MdNotifications color="#FFB547"/></div>
                        <div>
                            <div style={styles.labelTitle}>Smart Notifications</div>
                            <div style={styles.labelDesc}>Receive alerts for important events</div>
                        </div>
                    </div>
                    <div style={styles.switch} onClick={() => setNotifications(!notifications)}>
                        <div style={{...styles.switchKnob, transform: notifications ? 'translateX(20px)' : 'translateX(0)'}} />
                    </div>
                </div>

                { }
                <div style={styles.settingRow}>
                    <div style={styles.settingLabel}>
                        <div style={styles.iconCircle}><MdBolt color="#05CD99"/></div>
                        <div>
                            <div style={styles.labelTitle}>Energy Saver Mode</div>
                            <div style={styles.labelDesc}>Automatically optimize device usage</div>
                        </div>
                    </div>
                    <div style={styles.switch} onClick={() => setEnergySaver(!energySaver)}>
                        <div style={{...styles.switchKnob, transform: energySaver ? 'translateX(20px)' : 'translateX(0)'}} />
                    </div>
                </div>

                 { }
                 <div style={styles.settingRow}>
                    <div style={styles.settingLabel}>
                        <div style={styles.iconCircle}><MdMic color="#E31A1A"/></div>
                        <div>
                            <div style={styles.labelTitle}>Voice Control</div>
                            <div style={styles.labelDesc}>Enable voice commands for devices</div>
                        </div>
                    </div>
                    <div style={styles.switch} onClick={() => setVoiceControl(!voiceControl)}>
                        <div style={{...styles.switchKnob, transform: voiceControl ? 'translateX(20px)' : 'translateX(0)'}} />
                    </div>
                </div>

            </div>
        </div>
    );
};

const styles = {
    infoCard: { width: '100%', maxWidth: '600px', backgroundColor: '#fff', borderRadius: '20px', padding: '20px', boxShadow: '0 10px 30px rgba(0,0,0,0.05)', display: 'flex', alignItems: 'center', gap: '20px', marginTop: '-50px', zIndex: 10, position: 'relative' },
    iconBox: { width: '60px', height: '60px', borderRadius: '16px', backgroundColor: '#2B6FF4', display: 'flex', justifyContent: 'center', alignItems: 'center', boxShadow: '0 5px 15px rgba(43,111,244,0.3)' },
    
    settingRow: { display: 'flex', justifyContent: 'space-between', alignItems: 'center', padding: '20px', backgroundColor: '#fff', borderRadius: '16px', marginBottom: '15px', boxShadow: '0 5px 15px rgba(0,0,0,0.02)' },
    settingLabel: { display: 'flex', alignItems: 'center', gap: '15px' },
    iconCircle: { width: '40px', height: '40px', borderRadius: '50%', backgroundColor: '#F4F7FE', display: 'flex', justifyContent: 'center', alignItems: 'center' },
    labelTitle: { fontSize: '15px', fontWeight: '700', color: '#111C44' },
    labelDesc: { fontSize: '12px', color: '#A3AED0' },

    toggleGroup: { display: 'flex', backgroundColor: '#F4F7FE', borderRadius: '10px', padding: '4px' },
    toggleOption: { padding: '6px 12px', fontSize: '14px', fontWeight: '600', color: '#A3AED0', cursor: 'pointer', borderRadius: '8px' },
    toggleOptionActive: { padding: '6px 12px', fontSize: '14px', fontWeight: '600', color: '#2B6FF4', backgroundColor: '#fff', cursor: 'pointer', borderRadius: '8px', boxShadow: '0 2px 5px rgba(0,0,0,0.05)' },

    switch: { width: '44px', height: '24px', backgroundColor: '#E0E5F2', borderRadius: '12px', position: 'relative', cursor: 'pointer', transition: 'background-color 0.2s' },
    switchKnob: { width: '20px', height: '20px', backgroundColor: '#fff', borderRadius: '50%', position: 'absolute', top: '2px', left: '2px', transition: 'transform 0.2s', boxShadow: '0 2px 5px rgba(0,0,0,0.1)' }
};

export default Step6Settings;
