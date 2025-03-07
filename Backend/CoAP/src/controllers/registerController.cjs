const usersDB = require('../database/dbUsers.cjs');
const bcrypt = require('bcrypt');

const handleNewUser = async (req, res) => {
    const { user, pwd, role } = req.body;
    if (!user || !pwd) return res.sendStatus(400).json({ 'message': 'Username and password are required.' });
    const duplicate = await usersDB.getUser(user);
    if (duplicate) return res.sendStatus(409);
    try {
        const hashedPwd = await bcrypt.hash(pwd, 10);
        var newUser;
        if (role === 3621) {
            newUser = { "username": user, "roles": { "Admin": 3621 }, "password": hashedPwd };
        } else {
            newUser = { "username": user, "roles": { "User": 1012 }, "password": hashedPwd };
        }

        const result = await usersDB.addUser(newUser);
        res.sendStatus(201).json(result);
    } catch (err) {
        res.sendStatus(500).json({ 'message': err.message });
    }
}

module.exports = { handleNewUser };