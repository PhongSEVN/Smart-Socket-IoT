import React, { useState } from 'react';
import { MdArrowBack } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On } from 'react-icons/bs';
import ScenesList from './ScenesList';

const LampView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [brightness, setBrightness] = useState(75);
    const [color, setColor] = useState('#FFD700');

    const lampImg = require('../../assets/img/devices/lamp.png');

    const brightnessSliderStyle = {
        ...styles.volumeSlider,
        background: `linear-gradient(to right, #FFD700 0%, #FFD700 ${brightness}%, #F4F7FE ${brightness}%, #F4F7FE 100%)`
    };

    return (
        <div style={styles.detailContainer}>
            <div style={styles.leftCol}>
                <div style={styles.breadCrumb}>
                    <div style={styles.backButton} onClick={onBack}> <MdArrowBack /> </div>
                    <div style={{ marginLeft: '15px' }}>
                        <div style={styles.crumbLabel}>Living room</div>
                        <div style={styles.crumbTitle}>Smart Lamp</div>
                    </div>
                </div>

                <div style={styles.productDisplay}>
                    <div style={styles.circleBg}></div>
                    <img src={lampImg} alt="Smart Lamp" style={styles.productImage} />
                </div>

                <div style={styles.controlsSection}>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Power</span>
                        <div onClick={() => setIsOn(!isOn)} style={{ cursor: 'pointer' }}>
                            {isOn ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Brightness</span>
                        <div style={styles.sliderContainer}>
                            <input
                                type="range"
                                min="0"
                                max="100"
                                value={brightness}
                                onChange={(e) => setBrightness(parseInt(e.target.value))}
                                style={brightnessSliderStyle}
                            />
                            <span style={{ marginLeft: '15px', fontSize: '12px', color: '#A3AED0' }}>{brightness}%</span>
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Color</span>
                        <input
                            type="color"
                            value={color}
                            onChange={(e) => setColor(e.target.value)}
                            style={{ width: '60px', height: '40px', border: 'none', borderRadius: '10px', cursor: 'pointer' }}
                        />
                    </div>
                </div>
            </div>
            <div style={styles.rightCol}>
                <ScenesList limit={3} />
            </div>
        </div>
    );
};

const styles = {
    detailContainer: {
        display: 'flex',
        gap: '40px',
        height: '100%'
    },
    leftCol: {
        flex: 1,
        borderRight: '1px solid #F4F7FE',
        paddingRight: '40px',
        display: 'flex',
        flexDirection: 'column'
    },
    rightCol: {
        flex: 1,
        display: 'flex',
        flexDirection: 'column',
        gap: '30px'
    },
    breadCrumb: {
        display: 'flex',
        alignItems: 'center',
        marginBottom: '40px'
    },
    backButton: {
        width: '40px',
        height: '40px',
        borderRadius: '12px',
        backgroundColor: '#F4F7FE',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        cursor: 'pointer',
        color: '#2B3674'
    },
    crumbLabel: {
        fontSize: '12px',
        color: '#A3AED0'
    },
    crumbTitle: {
        fontSize: '20px',
        fontWeight: '700',
        color: '#2B3674'
    },
    productDisplay: {
        position: 'relative',
        flex: 1,
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        minHeight: '300px'
    },
    circleBg: {
        position: 'absolute',
        width: '300px',
        height: '300px',
        borderRadius: '50%',
        border: '1px solid #F4F7FE',
        zIndex: 1
    },
    productImage: {
        position: 'relative',
        zIndex: 2,
        width: '200px',
        height: '250px',
        objectFit: 'contain'
    },
    controlsSection: {
        display: 'flex',
        flexDirection: 'column',
        gap: '25px',
        paddingBottom: '20px'
    },
    controlRow: {
        display: 'flex',
        justifyContent: 'space-between',
        alignItems: 'center'
    },
    controlLabel: {
        fontSize: '16px',
        fontWeight: '500',
        color: '#2B3674'
    },
    sliderContainer: {
        display: 'flex',
        alignItems: 'center',
        width: '250px'
    },
    volumeSlider: {
        flex: 1,
        height: '8px',
        borderRadius: '10px',
        outline: 'none',
        background: 'linear-gradient(to right, #2B6FF4 0%, #2B6FF4 70%, #F4F7FE 70%, #F4F7FE 100%)',
        WebkitAppearance: 'none',
        cursor: 'pointer'
    }
};

export default LampView;
