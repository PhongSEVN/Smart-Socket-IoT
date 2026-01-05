import React, { useState } from 'react';
import { MdArrowBack } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On } from 'react-icons/bs';
import ScenesList from './ScenesList';

const DiffuserView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [intensity, setIntensity] = useState(60);
    const [timer, setTimer] = useState(30);

    const diffuserImg = require('../../assets/img/devices/diffuser.png');

    const intensitySliderStyle = {
        ...styles.volumeSlider,
        background: `linear-gradient(to right, #9D4EDD 0%, #9D4EDD ${intensity}%, #F4F7FE ${intensity}%, #F4F7FE 100%)`
    };

    return (
        <div style={styles.detailContainer}>
            <div style={styles.leftCol}>
                <div style={styles.breadCrumb}>
                    <div style={styles.backButton} onClick={onBack}> <MdArrowBack /> </div>
                    <div style={{ marginLeft: '15px' }}>
                        <div style={styles.crumbLabel}>Bedroom</div>
                        <div style={styles.crumbTitle}>Aroma Diffuser</div>
                    </div>
                </div>

                <div style={styles.productDisplay}>
                    <div style={styles.circleBg}></div>
                    <img src={diffuserImg} alt="Diffuser" style={styles.productImage} />
                </div>

                <div style={styles.controlsSection}>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Power</span>
                        <div onClick={() => setIsOn(!isOn)} style={{ cursor: 'pointer' }}>
                            {isOn ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Mist Intensity</span>
                        <div style={styles.sliderContainer}>
                            <input
                                type="range"
                                min="0"
                                max="100"
                                value={intensity}
                                onChange={(e) => setIntensity(parseInt(e.target.value))}
                                style={intensitySliderStyle}
                            />
                            <span style={{ marginLeft: '15px', fontSize: '12px', color: '#A3AED0' }}>{intensity}%</span>
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Timer (minutes)</span>
                        <div style={{ display: 'flex', gap: '10px', alignItems: 'center' }}>
                            <button onClick={() => setTimer(Math.max(0, timer - 15))} style={styles.tempBtn}>-</button>
                            <span style={{ fontWeight: '700', color: '#2B3674', fontSize: '18px', minWidth: '50px', textAlign: 'center' }}>{timer}</span>
                            <button onClick={() => setTimer(Math.min(120, timer + 15))} style={styles.tempBtn}>+</button>
                        </div>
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
        background: 'linear-gradient(to right, #9D4EDD 0%, #9D4EDD 70%, #F4F7FE 70%, #F4F7FE 100%)',
        WebkitAppearance: 'none',
        cursor: 'pointer'
    },
    tempBtn: {
        width: '30px',
        height: '30px',
        borderRadius: '50%',
        border: '1px solid #E0E5F2',
        backgroundColor: '#fff',
        color: '#2B3674',
        fontSize: '18px',
        fontWeight: '700',
        cursor: 'pointer',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center'
    }
};

export default DiffuserView;
