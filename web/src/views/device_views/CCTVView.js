import React, { useState } from 'react';
import { MdArrowBack } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On } from 'react-icons/bs';
import ScenesList from './ScenesList';

const CCTVView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [isRecording, setIsRecording] = useState(true);
    const [nightVision, setNightVision] = useState(false);

    const cctvImg = require('../../assets/img/devices/cctv.png');

    return (
        <div style={styles.detailContainer}>
            <div style={styles.leftCol}>
                <div style={styles.breadCrumb}>
                    <div style={styles.backButton} onClick={onBack}> <MdArrowBack /> </div>
                    <div style={{ marginLeft: '15px' }}>
                        <div style={styles.crumbLabel}>Backyard</div>
                        <div style={styles.crumbTitle}>CCTV Camera</div>
                    </div>
                </div>

                <div style={styles.productDisplay}>
                    <div style={styles.circleBg}></div>
                    <img src={cctvImg} alt="CCTV" style={styles.productImage} />
                </div>

                <div style={styles.controlsSection}>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Power</span>
                        <div onClick={() => setIsOn(!isOn)} style={{ cursor: 'pointer' }}>
                            {isOn ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Recording</span>
                        <div onClick={() => setIsRecording(!isRecording)} style={{ cursor: 'pointer' }}>
                            {isRecording ? <BsToggle2On size={30} color="#FF4757" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Night Vision</span>
                        <div onClick={() => setNightVision(!nightVision)} style={{ cursor: 'pointer' }}>
                            {nightVision ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                </div>
            </div>
            <div style={styles.rightCol}>
                <div style={styles.spotifyCard}>
                    <div style={{ fontWeight: '700', marginBottom: '15px', color: '#2B3674' }}>Security Feed</div>
                    <div style={{
                        width: '100%',
                        height: '200px',
                        backgroundColor: nightVision ? '#1a1a1a' : '#000',
                        borderRadius: '15px',
                        display: 'flex',
                        alignItems: 'center',
                        justifyContent: 'center',
                        color: nightVision ? '#00ff00' : '#fff',
                        position: 'relative'
                    }}>
                        {isOn ? (
                            <>
                                <span>🎥 {nightVision ? 'Night Vision' : 'Live'}</span>
                                {isRecording && <div style={{
                                    position: 'absolute',
                                    top: '10px',
                                    right: '10px',
                                    width: '12px',
                                    height: '12px',
                                    borderRadius: '50%',
                                    backgroundColor: '#FF4757',
                                    animation: 'blink 1s infinite'
                                }}></div>}
                            </>
                        ) : '📴 Camera Off'}
                    </div>
                </div>
                <ScenesList limit={2} />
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
    spotifyCard: {
        backgroundColor: '#fff',
        borderRadius: '20px',
        padding: '20px',
        boxShadow: '0 10px 30px rgba(0,0,0,0.05)',
        border: '1px solid #F4F7FE'
    }
};

export default CCTVView;
